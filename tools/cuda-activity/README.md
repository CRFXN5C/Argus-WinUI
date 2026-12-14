# Argus CUDA 活跃率

在 Windows x64 的 NVIDIA WDDM 显卡上跟踪主动启动的 Python 脚本。使用 NVIDIA CUPTI 12.9 的并发内核记录，主程序无需安装 CUDA Toolkit。使用脚本本身的 64 位 Python 环境执行。

从 Visual Studio 2022 x64 开发者终端运行 `python build.py D:\ArgusCuda`，目标目录必须尚不存在。需要 MSVC、Windows SDK、可访问 PyPI 的 pip 和兼容的 NVIDIA 驱动。构建脚本将依赖安装到指定目录，同时测试重叠区间、窗口裁剪和空窗。

切换到输出目录并打开支持此功能的 Argus。在“性能”中选择相应的 NVIDIA 显卡，运行以下命令之一。

```powershell
python .\argus_cuda.py .\demo.py 5
python .\argus_cuda.py --device 0 D:\project\train.py --epochs 2
```

示例每轮约 4 秒，依次空闲、填充显存、计算、空闲。使用前先设置 CUDA_VISIBLE_DEVICES，序号按该进程可见设备排列。跟踪器会在脚本前初始化 CUDA。脚本通过 runpy 执行，适用于普通 Python 脚本，不支持交互式解释器、子进程或已经运行的任务。不要与其他 CUPTI 分析器同时使用。跟踪可能增加开销。

每个 Windows 会话中每张卡只允许一个采集任务。按显卡 LUID 关联，每 250 毫秒更新，显示约一秒前结束的一秒窗口。统计 CUDA 内核执行区间的并集，排除单独的复制与显存填充。超长内核、异步缓冲区和 Python 线程阻塞可能使数据迟到或低估。缓冲丢失、过期或未采集时留空。共享内存读数只供本地展示，不作为权限判断依据。停止脚本即停止采集，不写入历史数据库。
