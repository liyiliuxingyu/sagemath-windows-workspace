========================================================================
  SageMath 10.9  Windows 完整版（虚拟机方案）
  开箱即用的完整 SageMath：GAP / PARI-GP / Maxima / Singular / FLINT
========================================================================

【这是什么】
  这是 SageMath 10.9 的完整发行版（不是精简版、不是网页版），
  装在一台精简的 Ubuntu 22.04 虚拟机里，由 Windows 双击启动器调用。
  Windows 上不需要安装 WSL、Cygwin、MSYS2，也不需要编译任何东西。

【怎么用】（最简单的三步）
  1. 双击桌面上的 "SageMath 终端" 图标（或本目录下的
     "启动 SageMath 终端.cmd"）。
  2. 第一次启动需要约 40~90 秒（首次或恢复快照后）（之后可用"停止 SageMath"保存状态，再开就只需几秒）。
  3. 出现 sage: 提示符后，输入 2+2 回车即可开始计算。
     输入 exit 退出 SageMath（虚拟机仍在后台运行）。

【三个主要入口】
  启动 SageMath 终端.cmd        -> 交互式 SageMath 命令行
  启动 SageMath Notebook.cmd    -> 浏览器里的 JupyterLab（SageMath 内核）
  停止 SageMath（保存状态）.cmd -> 保存虚拟机状态，下次秒开
  （另有：打开 SageMath Shell、查看状态、运行自检、创建桌面快捷方式）

【Notebook 地址】
  http://127.0.0.1:8888/lab?token=sage
  （由 "启动 SageMath Notebook.cmd" 自动打开）

【示例与文档】
  示例脚本：虚拟机内 ~/examples/（8 个主题示例）
  示例笔记本：虚拟机内 ~/notebooks/SageMath-快速入门.ipynb
  本目录 docs/     ：使用手册、快速入门、功能清单、常见问题、技术说明
  官方文档（在线）：https://doc.sagemath.org/html/en/index.html

【系统要求】
  Windows 10/11 64 位；内存 4GB 以上（建议 8GB）；本目录约需 8~9 GB 磁盘。
  VirtualBox 6.1.50 已安装在本机（C:\Program Files\Oracle\VirtualBox）。

【原理一句话】
  SageMath 官方从未提供不依赖 POSIX 层的 Windows 原生完整版；
  本方案在不用 WSL/Cygwin/MSYS2 的前提下，用虚拟机运行官方完整发行版，
  由 Windows 原生启动器 + 端口转发 + SSH 提供本地使用体验。

  详见 docs/技术说明.md 与 docs/功能清单与验证.md。

  版本：SageMath 10.9 · Ubuntu 22.04.5 · VirtualBox 6.1.50
========================================================================

【许可】
  本项目仅做“打包/启动层”集成。内含：
  - SageMath（GPLv2+）：https://www.sagemath.org  源代码可向官方获取；
  - Ubuntu 22.04 LTS 基础系统（各类自由软件许可）；
  - VirtualBox 未包含在本目录，由本机单独安装（VirtualBox 6.1 为 Oracle 的
    GPLv2 开源版本，Extension Pack 未安装）。
  AppImage 原样来自 https://github.com/3-manifolds/sage_appimage （GPLv2+）。
  请在遵守相应开源许可的前提下使用与再分发。
