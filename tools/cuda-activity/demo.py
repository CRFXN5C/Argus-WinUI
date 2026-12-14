"""Generate alternating idle, memory-only and CUDA kernel phases on device 0."""

import ctypes as c
import sys
import time

P = c.c_void_p
L = c.c_uint64
d = c.WinDLL("nvcuda.dll", winmode=0x800)


def call(f, *a):
    r = f(*a)
    if r:
        raise RuntimeError(f.__name__, r)


ptx = b""".version 7.0
.target sm_70
.address_size 64
.visible .entry spin(){
.reg .u64 a,b;
.reg .pred p;
mov.u64 a,%globaltimer;
loop:
mov.u64 b,%globaltimer;
sub.u64 b,b,a;
setp.lt.u64 p,b,5000000;
@p bra loop;
ret;
}"""


def workload():
    call(d.cuInit, 0)
    ctx = P()
    m = P()
    f = P()
    mem = L()
    call(d.cuCtxCreate_v2, c.byref(ctx), 0, 0)
    call(d.cuModuleLoadData, c.byref(m), ptx)
    call(d.cuModuleGetFunction, c.byref(f), m, b"spin")
    call(d.cuMemAlloc_v2, c.byref(mem), 2**20)
    for phase in ["idle", "memset", "compute", "idle"] * int(
        sys.argv[1] if len(sys.argv) > 1 else 1
    ):
        begin = time.monotonic()
        while time.monotonic() - begin < 1:
            if phase == "idle":
                time.sleep(0.02)
            elif phase == "memset":
                call(d.cuMemsetD8_v2, mem, 1, 2**20)
                time.sleep(0.003)
            else:
                call(d.cuLaunchKernel, f, 32, 1, 1, 64, 1, 1, 0, None, None, None)
            call(d.cuCtxSynchronize)
        print(phase, flush=True)
    call(d.cuCtxDestroy_v2, ctx)


if __name__ == "__main__":
    workload()
