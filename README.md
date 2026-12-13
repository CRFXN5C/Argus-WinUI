<div align="center">

<a id="argus"></a>

# Argus-WinUI by FXN5C

**Windows 11 风格的任务管理器** · [浅色预览](docs/images/win11/processes-light.png) · [深色预览](docs/images/win11/processes-dark.png) · [从源码构建](#从源码构建)

</div>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/images/win11/processes-dark.png">
  <img src="docs/images/win11/processes-light.png" width="100%" alt="Argus 进程页，左侧是折叠导航，顶部是搜索和运行新任务，进程按 CPU 占用降序排列">
</picture>

在同一行看清应用占用了多少 **CPU、内存、磁盘、GPU 和网络资源**。同一列里，占用越高，单元格的底色越醒目。比如图中的 Microsoft Edge 占用 11% 的 CPU，同时使用了 2.67 GB 内存和 15.3 MB/s 网络带宽。

默认显示**名称、PID、CPU、内存、磁盘、网络和 GPU**。磁盘列合计读写速率。右键单击表头，选择「选择列」可分别查看读写、I/O、线程和句柄。升级会保留已有布局，选择「恢复默认列」可切回七列并重置列宽和顺序。

新配置默认收起左侧导航、顶部概况带和右侧详情栏，也可以在设置中切回顶部导航。

| 展开侧栏，查看性能 | 从进程页运行新任务 |
| --- | --- |
| [![浅色性能页，展开侧栏后显示九个页面名称、设备列表和 CPU 曲线](docs/images/win11/performance-light.png)](docs/images/win11/performance-light.png) | [![深色进程页上的运行新任务对话框，默认以当前用户普通权限运行](docs/images/win11/task-dark.png)](docs/images/win11/task-dark.png) |
| 按 <kbd>Ctrl</kbd> + <kbd>2</kbd> 看最近 60 秒的 CPU 曲线，按住 <kbd>Ctrl</kbd> 暂停刷新，松开后继续。 | 点击命令栏的 **运行新任务**，或按 <kbd>Ctrl</kbd> + <kbd>N</kbd>。输入 `notepad` 并回车即可打开记事本，按 <kbd>Esc</kbd> 可取消。 |

<sub>截图来自本分支的 Windows 11 实际窗口，进程和读数使用项目演示数据。点击图片可查看原图。</sub>

## 试用这个分支

**Argus-WinUI by FXN5C** 是 [Ray-lea/Argus](https://github.com/Ray-lea/Argus) 的非官方界面改版，更新于 2026-12-13。**上游 Releases 和官网下载的是原版。** 想体验图中的布局，请按下方步骤构建 `win11-task-manager` 分支。

<details>
<summary>交给 AI 助手构建和验证</summary>

> 请在有 PowerShell、Git 和编译环境的 Windows x64 电脑上，按本页和 AGENTS.md 构建 <https://github.com/CRFXN5C/Argus-WinUI> 的 win11-task-manager 分支，用普通权限启动免安装版，验证左侧导航、按 PID 搜索和新任务弹窗，以后从本地 target/release/argus.exe 启动，保留系统任务管理器。

</details>

### 从源码构建

准备好 Git、Visual Studio 的“使用 C++ 的桌面开发”工作负载、Rust 1.100 或更高版本的 MSVC 工具链、Node.js 24.22.3+（24.x）或 26.13.1+（26.x）以及 pnpm 12.26.0。首次构建需要联网下载依赖。

在 Windows x64 的 PowerShell 中，从准备存放源码的目录运行以下命令。

```powershell
git clone --branch win11-task-manager https://github.com/CRFXN5C/Argus-WinUI.git Argus-WinUI
Set-Location Argus-WinUI
pnpm install --frozen-lockfile
node scripts/build.mjs
.\target\release\argus.exe
```

打开进程页后，按 <kbd>Ctrl</kbd> + <kbd>F</kbd> 输入 `argus.exe`，应能看到 Argus-WinUI by FXN5C 自身的进程。清空搜索即可恢复列表。

**需要安装版时**，装好 NSIS 3.13，在仓库根目录运行 `node scripts/build.mjs --installer`。生成的 x64 安装包位于 `target/release/bundle/nsis/`。本分支的本地构建未签名，安装需要管理员权限。安装包沿用原版的应用标识，可能覆盖已有安装，检查更新只使用 [CRFXN5C/Argus-WinUI Releases](https://github.com/CRFXN5C/Argus-WinUI/releases)。

### 应用内更新

稳定版和测试版分别读取本仓库最新正式发行版中的 `latest.json` 和 `beta.json`。自动线路优先直连 GitHub，网络失败时可通过加速代理请求同一仓库。没有公开发行版时，程序不会从原作者仓库下载更新。旧版缓存不会用于此分支。

安装版只接受签名和版本校验通过的安装包。直接上传 EXE 不会启用自动安装。目前保留原有签名校验，尚未配置本分支独立的发布签名。免安装版可从本仓库的发行页手动下载。

## 更多功能与文档

[使用指南](docs/guide/README.md) · [开发指南](docs/development/README.md) · [设计说明](docs/design/README.md) · [已知问题](docs/known-issues.md) · [隐私说明](PRIVACY.md)

<details>
<summary>展开查看上游功能演示、系统要求和快捷键</summary>

以下为原项目的功能说明和示意图。当前分支的界面以页首截图为准。

## ⚡ 与系统任务管理器对比

| | Argus | 系统任务管理器 |
| --- | --- | --- |
| 页面切换与排序 | 28–52 ms | 127–871 ms |
| 冷启动 | 739 ms | 2970 ms |
| 资源占用的历史 | 默认保留 30 天，可回看任一时刻最忙的进程 | 性能页曲线显示最近 60 秒 |
| 硬件读数 | CPU 温度（需开启内核传感器）与功耗、磁盘健康与 SMART 属性 | 不显示 CPU 温度与磁盘健康 |
| 排查 | 文件占用、端口与连接、资源泄漏提示 | 无；连接与文件句柄需借助资源监视器 |

表中耗时为空闲电脑上从单击（冷启动从启动程序）到窗口完整显示目标画面的中位数。电脑繁忙时差距更大：系统任务管理器排序要等 2.5 秒，Argus 仍在 100 ms 以内。完整对比与测量条件见[与系统任务管理器对比](docs/start/comparison.md)。

## ✨ 特性

<table>
<tr>
<td width="50%" valign="top"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/features/processes-zh-CN-dark.svg"><img src="docs/images/features/processes-zh-CN-light.svg" width="390" alt="进程页从按应用视图切换到进程树，再搜索 code，筛选出 Visual Studio Code 及其子进程"></picture><br><b>进程</b>：按应用、进程树或列表查看，支持搜索、排序与结束进程树。可多选进程并批量结束或调整优先级。可能泄漏句柄或进程的程序会单独标出。</td>
<td width="50%" valign="top"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/features/performance-zh-CN-dark.svg"><img src="docs/images/features/performance-zh-CN-light.svg" width="390" alt="性能页显示 CPU 利用率、速度、温度与功耗，以及每个性能核与能效核的曲线"></picture><br><b>性能</b>：CPU 每核心、频率、温度与功耗，以及内存、磁盘（含健康状况与 SMART 属性）、网络与 GPU</td>
</tr>
<tr>
<td width="50%" valign="top"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/features/history-zh-CN-dark.svg"><img src="docs/images/features/history-zh-CN-light.svg" width="390" alt="在历史页的时间范围列表中选择 3 天，再先后单击曲线上的两个时段，下方列出各时段最忙的进程"></picture><br><b>历史回溯</b>：选择时间范围后单击曲线上的任意时刻，查看当时最忙的进程</td>
<td width="50%" valign="top"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/features/files-zh-CN-dark.svg"><img src="docs/images/features/files-zh-CN-light.svg" width="390" alt="将表格文件拖入窗口后，对话框列出占用它的 Excel 与资源管理器，并结束其中一个进程"></picture><br><b>文件占用</b>：将文件或文件夹拖入窗口，列出占用它的进程</td>
</tr>
<tr>
<td width="50%" valign="top"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/features/rules-zh-CN-dark.svg"><img src="docs/images/features/rules-zh-CN-light.svg" width="390" alt="右键单击 HandBrake，将优先级设为低，再开启效率模式"></picture><br><b>右键调整</b>：设置优先级、开启效率模式，或添加规则在每次启动时应用</td>
<td width="50%" valign="top"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/features/ports-zh-CN-dark.svg"><img src="docs/images/features/ports-zh-CN-light.svg" width="390" alt="在连接页搜索 8080，找到监听该端口与连接该端口的进程，并断开连接"></picture><br><b>连接与端口</b>：按端口查找连接及所属进程，可直接断开</td>
</tr>
<tr>
<td colspan="2" valign="top"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/features/ai-zh-CN-dark.svg"><img src="docs/images/features/ai-zh-CN-light.svg" width="806" alt="AI 客户端询问昨天下午电脑为何变卡，经 MCP 调用 Argus 的两个工具后作答；旁边的 Argus 历史页标出 15:05–15:20，并列出这段时间最忙的进程"></picture><br><b>AI 访问</b>：本机的 AI 客户端可通过 MCP 只读查询进程、性能、历史记录、服务与启动项，默认关闭（<a href="docs/guide/settings/ai-access.md">使用说明</a>）</td>
</tr>
</table>

<table>
<tr>
<td width="50%" valign="top"><b>服务与启动项</b><br>启停、删除服务，修改启动类型；启用、禁用或删除启动项。启动页包含非系统计划任务，可按位置筛选。</td>
<td width="50%" valign="top"><b>托盘与监控</b><br>托盘图标实时显示 CPU 占用，桌面监控与任务栏监控常驻显示读数；<kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>Esc</kbd> 随时显示或隐藏窗口</td>
</tr>
<tr>
<td width="50%" valign="top"><b>替换任务管理器</b><br>可<a href="docs/architecture/task-manager.md">替换系统任务管理器</a>并响应 <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>Esc</kbd>；可运行新任务、重新启动资源管理器。运行新任务时可选择五种运行身份。</td>
<td width="50%" valign="top"><b>外观与语言</b><br>Mica 材质，跟随系统强调色与深浅主题；支持 11 种界面语言</td>
</tr>
<tr>
<td width="50%" valign="top"><b>应用内更新</b><br>稳定版与测试版通道，后台下载，可查看更新说明</td>
<td width="50%" valign="top"><b>权限与隐私</b><br>标准权限即可查看全部进程；特权服务与管理员运行可按需开启。不含使用遥测与自动崩溃上报（<a href="PRIVACY.md#简体中文">隐私策略</a>）</td>
</tr>
</table>

<details>
<summary><b>在 AI 客户端中添加 Argus</b></summary>

先在设置页的 **AI 访问**分组中开启**允许 AI 客户端访问**，再按以下任一方式添加：

- **交给 AI 客户端**：单击**交给 AI 配置**卡片中的**复制指令**，发送给可执行命令或编辑文件的 AI 客户端（例如编程助手），由其写入自身的 MCP 配置。
- **手动添加**：单击**客户端配置**卡片中的**复制配置**，合并到 AI 客户端的 MCP 配置文件中。内容与以下示例类似，程序路径以卡片中显示的为准：

```json
{
  "mcpServers": {
    "argus": {
      "command": "C:\\Program Files\\Argus\\argus.exe",
      "args": ["--mcp"]
    }
  }
}
```

AI 客户端只能读取数据，不能结束进程或更改设置；命令行、窗口标题、账户名、网络连接与地址不对其提供。AI 客户端可能把查询结果发送给其使用的模型服务，开启前请确认该客户端的隐私规则。详见 [AI 访问](docs/guide/settings/ai-access.md)。

</details>

<sub>受 README 篇幅与图片格式所限，以上演示为依据程序界面重新绘制的简化示意，所示进程与数据均为示例，仅供参考；实际界面与功能以程序为准。在 [官方网站](https://argustask.com/) 可直接在浏览器中交互体验完整界面与功能导览，无需下载安装。</sub>

## 💻 系统要求

- **操作系统**：Windows 10 22H2（内部版本 19045）及以上版本（含 Windows 11），支持 x64 与 ARM64 架构
- **图形**：支持 DirectX 11 的图形设备与驱动

已验证的系统版本、功能差异与权限要求详见[兼容范围](docs/guide/hardware-data.md#系统兼容范围)。

## 🔑 快捷键

| 操作 | 按键 |
| --- | --- |
| 切换页面 | <kbd>Ctrl</kbd>+<kbd>1</kbd> … <kbd>Ctrl</kbd>+<kbd>9</kbd> |
| 下一个 / 上一个页面 | <kbd>Ctrl</kbd>+<kbd>Tab</kbd> / <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>Tab</kbd> |
| 搜索进程 | <kbd>Ctrl</kbd>+<kbd>F</kbd> |
| 临时暂停刷新 | 按住 <kbd>Ctrl</kbd>，松开后恢复（进程页、性能页） |
| 打开详细信息 | <kbd>Enter</kbd> |
| 结束进程 | <kbd>Alt</kbd>+<kbd>E</kbd> 或 <kbd>Delete</kbd>（<kbd>Shift</kbd>+<kbd>Delete</kbd> 跳过确认） |
| 显示或隐藏窗口（全局） | <kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>Esc</kbd> |

完整按键列表可在“设置 → 快捷键 → 查看快捷键”中查看，更多操作说明请参阅[使用指南](docs/guide/README.md)。

</details>

<details>
<summary>上游项目的其他语言、签名策略和致谢</summary>

以下语言版本和签名策略由上游维护。本分支没有使用上游签名证书。

<a href="https://argustask.com/"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/website/zh-CN-dark.svg"><img src="docs/images/website/zh-CN-light.svg" alt="官网与在线体验"></picture></a>

<!-- languages:start · node scripts/lang-bar.mjs -->
<p align="center">
  <a href="#argus"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/languages/zh-CN-active-dark.svg"><img src="docs/images/languages/zh-CN-active-light.svg" alt="简体中文" height="32"></picture></a>
  <a href="readme/README.zh-TW.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/languages/zh-TW-inactive-dark.svg"><img src="docs/images/languages/zh-TW-inactive-light.svg" alt="繁體中文" height="32"></picture></a>
  <a href="readme/README.en.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/languages/en-inactive-dark.svg"><img src="docs/images/languages/en-inactive-light.svg" alt="English" height="32"></picture></a>
  <a href="readme/README.es.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/languages/es-inactive-dark.svg"><img src="docs/images/languages/es-inactive-light.svg" alt="Español" height="32"></picture></a>
  <a href="readme/README.de.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/languages/de-inactive-dark.svg"><img src="docs/images/languages/de-inactive-light.svg" alt="Deutsch" height="32"></picture></a>
  <a href="readme/README.ja.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/languages/ja-inactive-dark.svg"><img src="docs/images/languages/ja-inactive-light.svg" alt="日本語" height="32"></picture></a>
  <a href="readme/README.ko.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/languages/ko-inactive-dark.svg"><img src="docs/images/languages/ko-inactive-light.svg" alt="한국어" height="32"></picture></a>
  <br>
  <a href="readme/README.fr.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/languages/fr-inactive-dark.svg"><img src="docs/images/languages/fr-inactive-light.svg" alt="Français" height="32"></picture></a>
  <a href="readme/README.ru.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/languages/ru-inactive-dark.svg"><img src="docs/images/languages/ru-inactive-light.svg" alt="Русский" height="32"></picture></a>
  <a href="readme/README.tr.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/languages/tr-inactive-dark.svg"><img src="docs/images/languages/tr-inactive-light.svg" alt="Türkçe" height="32"></picture></a>
  <a href="readme/README.pt-BR.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/languages/pt-BR-inactive-dark.svg"><img src="docs/images/languages/pt-BR-inactive-light.svg" alt="Português (Brasil)" height="32"></picture></a>
  <a href="readme/README.uk.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/languages/uk-inactive-dark.svg"><img src="docs/images/languages/uk-inactive-light.svg" alt="Українська" height="32"></picture></a>
  <a href="readme/README.ar.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/languages/ar-inactive-dark.svg"><img src="docs/images/languages/ar-inactive-light.svg" alt="العربية" height="32"></picture></a>
</p>
<!-- languages:end -->

<a id="code-signing-policy"></a>

## 🔐 代码签名策略（Code signing policy）

免费代码签名服务由 [SignPath.io](https://about.signpath.io/) 提供，代码签名证书由 [SignPath Foundation](https://signpath.org/) 提供。

Free code signing provided by [SignPath.io](https://about.signpath.io/), certificate by [SignPath Foundation](https://signpath.org/).

当前已接入测试签名，正式发布仍使用未签署 Windows Authenticode 的文件。正式签名启用后，签名范围为本仓库源码经 GitHub Actions 构建的 Argus 主程序、任务管理器辅助程序、卸载程序与安装程序；随附的第三方程序保留其原有签名。

- **代码提交与审查（Committers and reviewers）**：[@Ray-lea](https://github.com/Ray-lea)，负责维护代码及审查外部贡献。
- **签名审批（Approvers）**：[@Ray-lea](https://github.com/Ray-lea)，负责人工批准每个正式签名请求。
- **隐私策略（Privacy policy）**：[简体中文](PRIVACY.md#简体中文) · [English](PRIVACY.md#english)。说明默认开启的更新检查、代理回退、按需下载 PawnIO、主动反馈及第三方服务的数据处理。

应用内更新使用独立的 Minisign 发布密钥校验安装包与版本号；Windows Authenticode 用于验证可执行文件的签名者。

## 🙏 致谢

Argus 构建于以下开源项目之上，谨致谢忱：

| 项目 | 用途 |
| --- | --- |
| [GPUI Kit](https://gpui-kit.com/) | 原生桌面组件、窗口、表格与曲线 |
| [windows-rs](https://github.com/microsoft/windows-rs) | Windows 原生接口的 Rust 绑定 |
| [Biome](https://biomejs.dev/)、[NSIS](https://nsis.sourceforge.io/) | 开发检查与 Windows 打包 |
| [serde](https://serde.rs/)、[reqwest](https://github.com/seanmonstar/reqwest) 等 Rust crate | 序列化、网络请求等基础功能 |
| [PawnIO](https://pawnio.eu/)、[PawnIO.Modules](https://github.com/namazso/PawnIO.Modules) | 可选内核传感器所用的签名驱动与采集模块 |
| [ZenStates-Core](https://github.com/irusanov/ZenStates-Core)、[LibreHardwareMonitor](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor)、[GNR-SMU](https://github.com/Kyworn/gnr-smu) | AMD SMU 表等 CPU 寄存器布局参考 |
| [Intel IGCL](https://github.com/intel/drivers.gpu.control-library)、[AMD ADL](https://github.com/GPUOpen-LibrariesAndSDKs/display-library) | 显卡遥测接口 |

全部第三方组件及其许可证声明见 [THIRD-PARTY-NOTICES.txt](THIRD-PARTY-NOTICES.txt)。

感谢 [LINUX DO](https://linux.do/) 社区的支持。

<!-- supporters:start · node scripts/supporters.mjs -->
<p align="center">
  <a href="https://github.com/bronyaicu" target="_blank" rel="noopener"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/images/supporters/bronyaicu-zh-CN-dark.svg"><img src="docs/images/supporters/bronyaicu-zh-CN-light.svg" width="720" alt="项目支持 &amp; 特别致谢：bronyaicu"></picture></a>
</p>
<!-- supporters:end -->

</details>

## 📄 许可证

Argus 是自由软件，依据 [GNU Affero General Public License](LICENSE) 第 3 版或任何更高版本（`AGPL-3.0-or-later`）发布。

<div align="center">
<br>
<sub>Argus · Windows 任务管理器 · © 2026 Argus contributors</sub>
</div>
