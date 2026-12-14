// Opt-in, in-process CUPTI collector. Never loaded by the Argus UI or service.
#define NOMINMAX
#include <windows.h>
#include <cupti_activity.h>
#include <algorithm>
#include <cstdint>
#include <mutex>
#include <vector>
#include <string>
#include <utility>

using Span = std::pair<uint64_t, uint64_t>;
constexpr uint64_t second = 1000000000;
static std::mutex lock;
static std::vector<Span> spans;
static bool incomplete;
static uint32_t ordinal;
static volatile LONG64* output;
static HANDLE mapping;
static decltype(&cuptiActivityGetNextRecord) next_record;
static decltype(&cuptiActivityGetNumDroppedRecords) dropped;
static decltype(&cuptiActivityFlushAll) flush;
static decltype(&cuptiGetTimestamp) timestamp_ns;
static decltype(&cuptiActivityDisable) disable;
static uint64_t valid_after;

static void CUPTIAPI request(uint8_t** ptr, size_t* bytes, size_t* limit) {
    *bytes = 1024 * 1024;
    *limit = 0;
    *ptr = static_cast<uint8_t*>(_aligned_malloc(*bytes, 8));
    if (!*ptr) {
        *bytes = 0;
        std::lock_guard guard(lock);
        incomplete = true;
    }
}

static void CUPTIAPI complete(CUcontext ctx, uint32_t stream, uint8_t* buf, size_t, size_t n) {
    size_t lost = 0;
    bool bad = dropped(ctx, stream, &lost) != CUPTI_SUCCESS || lost != 0;
    std::lock_guard guard(lock);
    CUpti_Activity* record = nullptr;
    while (n) {
        auto rc = next_record(buf, n, &record);
        if (rc == CUPTI_ERROR_MAX_LIMIT_REACHED) break;
        if (rc != CUPTI_SUCCESS) { bad = true; break; }
        if (record->kind != CUPTI_ACTIVITY_KIND_CONCURRENT_KERNEL) continue;
        auto k = reinterpret_cast<CUpti_ActivityKernel9*>(record);
        if (k->deviceId != ordinal) continue;
        if (!k->start || k->end < k->start || spans.size() >= spans.capacity()) {
            bad = true;
            continue;
        }
        spans.emplace_back(k->start, k->end);
    }
    incomplete |= bad;
    _aligned_free(buf);
}

static uint64_t busy(std::vector<Span>& intervals, uint64_t start, uint64_t end) {
    std::sort(intervals.begin(), intervals.end());
    uint64_t total = 0, cursor = start;
    for (auto [a,b] : intervals) {
        if (a >= end) break;
        a = std::max(a, cursor);
        b = std::min(b, end);
        if (a < b) { total += b - a; cursor = b; }
    }
    return total;
}

// Called once from the cooperating process before its first workload.
extern "C" __declspec(dllexport) int begin_trace(HMODULE api, uint32_t device) {
    if (!api || output) return -1;
    auto driver = LoadLibraryExW(L"nvcuda.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!driver) return -2;
    auto init = reinterpret_cast<decltype(&cuInit)>(GetProcAddress(driver, "cuInit"));
    auto luid_for = reinterpret_cast<decltype(&cuDeviceGetLuid)>(GetProcAddress(driver, "cuDeviceGetLuid"));
    uint64_t luid = 0;
    unsigned mask;
    if (!init || !luid_for || init(0) || luid_for(reinterpret_cast<char*>(&luid), &mask, device) || !luid)
        return -3;
    ordinal = device;
    decltype(&cuptiActivityRegisterCallbacks) callbacks;
    decltype(&cuptiActivityEnable) enable;
#define GET(var, name) var = reinterpret_cast<decltype(var)>(GetProcAddress(api, #name)); if (!var) return -4
    GET(callbacks, cuptiActivityRegisterCallbacks);
    GET(enable, cuptiActivityEnable);
    GET(disable, cuptiActivityDisable);
    GET(next_record, cuptiActivityGetNextRecord);
    GET(dropped, cuptiActivityGetNumDroppedRecords);
    GET(flush, cuptiActivityFlushAll);
    GET(timestamp_ns, cuptiGetTimestamp);
#undef GET
    try { spans.reserve(262144); } catch (...) { return -5; }
    std::wstring name = L"Local\\Argus.Cuda.v1." + std::to_wstring(luid);
    HANDLE map = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, 8, name.c_str());
    if (!map) return -6;
    if (GetLastError() == ERROR_ALREADY_EXISTS) { CloseHandle(map); return -7; }
    output = static_cast<volatile LONG64*>(MapViewOfFile(map, FILE_MAP_WRITE, 0, 0, 8));
    if (!output) { CloseHandle(map); return -8; }
    mapping = map; // Keep the named object discoverable for the full session.
    auto rc = callbacks(request, complete);
    if (rc) return rc;
    rc = enable(CUPTI_ACTIVITY_KIND_CONCURRENT_KERNEL);
    if (rc) return rc;
    rc = timestamp_ns(&valid_after);
    valid_after += 2 * second;
    return rc;
}

extern "C" __declspec(dllexport) int sample_trace() {
    uint64_t now;
    auto rc = timestamp_ns(&now);
    if (!rc) rc = flush(0);
    if (rc) { InterlockedExchange64(output, 0); return rc; }
    std::lock_guard guard(lock);
    if (incomplete) {
        valid_after = now + 2 * second;
        incomplete = false;
        spans.clear();
    }
    // CUPTI delivers completed buffers; let the most recent second settle.
    auto end = now - second;
    auto start = end - second;
    spans.erase(std::remove_if(spans.begin(), spans.end(), [=](Span x){return x.second <= start;}), spans.end());
    auto ns = busy(spans, start, end);
    auto word = now >= valid_after ? (GetTickCount64() << 16) | ((ns + 50000) / 100000) : 0;
    InterlockedExchange64(output, word);
    return 0;
}

extern "C" __declspec(dllexport) int end_trace() {
    InterlockedExchange64(output, 0);
    int rc = disable(CUPTI_ACTIVITY_KIND_CONCURRENT_KERNEL);
    UnmapViewOfFile(const_cast<LONG64*>(output));
    CloseHandle(mapping);
    return rc;
}

#ifdef ARGUS_CUDA_TEST
int main() {
    std::vector<Span> v{{180,300},{50,110},{100,120},{155,160},{110,120}};
    return busy(v,100,200) == 45 && busy(v,300,400) == 0 && busy(v,190,220) == 30 ? 0 : 1;
}
#endif
