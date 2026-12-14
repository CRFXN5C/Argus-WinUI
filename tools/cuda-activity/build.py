"""Build the optional helper in a fresh folder from an x64 VS developer shell."""

import shutil
import subprocess
import sys
from pathlib import Path

root = Path(__file__).resolve().parent
out = Path(sys.argv[1]).resolve()
out.mkdir(parents=True, exist_ok=False)
for name in ("argus_cuda.py", "demo.py"):
    shutil.copy2(root / name, out / name)
for folder, packages in (
    ("headers", ["nvidia-cuda-nvcc-cu12==12.9.86"]),
    ("sdk", ["nvidia-cuda-cupti-cu12==12.9.79", "nvidia-cuda-runtime-cu12==12.9.79"]),
):
    subprocess.run(
        [
            sys.executable,
            "-m",
            "pip",
            "install",
            "--no-deps",
            "--target",
            folder,
            *packages,
        ],
        cwd=out,
        check=True,
    )
cl = [
    "cl",
    "/nologo",
    "/utf-8",
    "/std:c++17",
    "/EHsc",
    "/O2",
    "/Iheaders/nvidia/cuda_nvcc/include",
    "/Isdk/nvidia/cuda_runtime/include",
    "/Isdk/nvidia/cuda_cupti/include",
    str(root / "collector.cpp"),
]
subprocess.run([*cl, "/LD", "/Fe:collector.dll"], cwd=out, check=True)
subprocess.run([*cl, "/DARGUS_CUDA_TEST", "/Fe:check.exe"], cwd=out, check=True)
subprocess.run([str(out / "check.exe")], cwd=out, check=True)
