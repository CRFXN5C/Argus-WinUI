//! Optional per-session CUDA telemetry. This never loads CUDA into Argus.
//! One read-only, aligned word per adapter: boot milliseconds + basis points.
use std::sync::atomic::{AtomicU64, Ordering};
use windows::Win32::Foundation::CloseHandle;
use windows::Win32::System::Memory::{
    FILE_MAP_READ, MapViewOfFile, OpenFileMappingW, UnmapViewOfFile,
};
use windows::Win32::System::SystemInformation::GetTickCount64;
use windows::core::HSTRING;

fn decode(word: u64, now: u64) -> Option<f32> {
    let tick = word >> 16;
    let bp = word & 0xffff;
    (tick != 0 && now.checked_sub(tick)? <= 2000 && bp <= 10000).then_some(bp as f32 / 100.)
}

fn read(id: &str) -> Option<f32> {
    let luid = id.parse::<u64>().ok()?;
    let name = HSTRING::from(format!(r"Local\Argus.Cuda.v1.{luid}"));
    // SAFETY: request exactly one aligned word; no pointers or lengths come from
    // the writer. A single atomic load pairs with InterlockedExchange64.
    unsafe {
        let handle = OpenFileMappingW(FILE_MAP_READ.0, false, &name).ok()?;
        let view = MapViewOfFile(handle, FILE_MAP_READ, 0, 0, 8);
        let _ = CloseHandle(handle);
        if view.Value.is_null() {
            return None;
        }
        let word = (*view.Value.cast::<AtomicU64>()).load(Ordering::Acquire);
        let _ = UnmapViewOfFile(view);
        decode(word, GetTickCount64())
    }
}

pub(super) fn attach(mut snapshot: argus_core::Snapshot) -> argus_core::Snapshot {
    for gpu in &mut snapshot.hardware.gpus {
        gpu.cuda_active = read(&gpu.info.id);
    }
    snapshot
}

#[cfg(test)]
mod tests {
    use super::decode;

    #[test]
    fn missing_stale_and_invalid_are_not_idle() {
        let sample = 1000 << 16;
        assert_eq!(decode(0, 1), None);
        assert_eq!(decode(sample, 1000), Some(0.));
        assert_eq!(decode(sample | 10000, 2000), Some(100.));
        assert_eq!(decode(sample | 10001, 1000), None);
        assert_eq!(decode(sample, 3001), None);
        assert_eq!(decode(sample, 999), None);
    }
}
