"""Launch a Python CUDA script with an opt-in, local CUPTI activity trace."""

import argparse
import ctypes as ct
import pathlib
import runpy
import sys
import threading


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--device", type=int, default=0, choices=range(128), metavar="N"
    )
    parser.add_argument("script", type=pathlib.Path)
    parser.add_argument("args", nargs=argparse.REMAINDER)
    options = parser.parse_args()
    script = options.script.resolve(strict=True)
    root = pathlib.Path(__file__).resolve().parent
    api = ct.WinDLL(str(root / "sdk/nvidia/cuda_cupti/bin/cupti64_2025.2.1.dll"))
    collector = ct.CDLL(str(root / "collector.dll"))
    collector.begin_trace.argtypes = [ct.c_void_p, ct.c_uint]
    result = collector.begin_trace(api._handle, options.device)
    if result == -7:
        raise SystemExit("Argus CUDA: this GPU already has an active trace")
    if result:
        raise SystemExit(f"Argus CUDA: cannot start CUPTI ({result})")
    stop = threading.Event()

    def sample():
        while not stop.wait(0.25):
            result = collector.sample_trace()
            if result:
                print(f"Argus CUDA: sample failed ({result})", file=sys.stderr)
                break

    worker = threading.Thread(target=sample, daemon=True)
    worker.start()
    try:
        sys.argv = [str(script), *options.args]
        sys.path[0] = str(script.parent)
        runpy.run_path(str(script), run_name="__main__")
    finally:
        stop.set()
        worker.join()
        result = collector.end_trace()
        if result:
            print(f"Argus CUDA: shutdown failed ({result})", file=sys.stderr)


if __name__ == "__main__":
    main()
