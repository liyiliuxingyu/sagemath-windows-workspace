# SageMath for Windows 交付项目（两种方案）

本仓库包含两套在 Windows 上使用 SageMath 的交付物：

| 方案 | 位置 | 是否原生 | 是否用虚拟机 | 功能完整度 |
| --- | --- | --- | --- | --- |
| **A. Windows 本地编译（最新要求）** | [native/](native/) | 是（MSVC 2019 本地编译） | 否 | 部分（实验版） |
| B. 虚拟机 + 官方完整发行版 | [dist/SageMath-Windows/](dist/SageMath-Windows/) | 否 | 是 | 完整（官方 10.9） |

---

## 方案 A：Windows 本地编译（不用虚拟机，不用 WSL/Cygwin/MSYS2）

### 结果

- **编译成功**：用 Visual Studio 2019 Build Tools（MSVC 19.29）在 Windows 10 1809
  本机直接编译 SageMath 10.10，editable install 成功（PIP_EXIT=0）。
- 依赖来自 conda-forge（Miniforge，Python 3.12），构建系统为 Sage 的 Meson 构建。
- 补齐了 mpfi 1.5.5 与 Singular 4.4.1 factory 两个 subproject（源码 vendoring），
  并为老版 MSVC 补了 C11 头文件垫片、修补了 FLINT 3.5 头文件、修复了若干
  Windows 移植问题（详见构建报告）。
- **自检 21/21 通过**：整数/有理数/实数、整数因子分解、符号表达式与求导、
  符号常量（pi/e/I）、符号 plot 绘图、多项式因子分解（ZZ/QQ/GF(p)）、矩阵与行列式、
  有限域、组合数学、图基础运算、列表绘图、Sage 预处理。
- 已清理 conda 包缓存（约 9 GB 文件）；因 conda 使用硬链接，实际释放的物理空间有限，
  环境本身仍可正常运行（自检 18/18）。
- 已启用 NTL 11.6 + gf2x（本轮新增），Sage 重新编译成功，NTL 相关模块可导入。
- 关于“所有包强制 Windows 构建”的逐包评估结论见
  [native/docs/全包强制构建评估.md](native/docs/全包强制构建评估.md)（MSVC 下无法全部构建，
  原因与可选路线见该报告）。
- 当前版本严格使用 **纯 Visual Studio (MSVC)** 工具链；MinGW 试验产物已删除。
  纯 MSVC 下的逐包可行性（PARI/GAP/Maxima/完整 Singular/LinBox 等为何仍不可行）见
  [native/docs/纯VisualStudio移植报告.md](native/docs/纯VisualStudio移植报告.md)。
- 第 9 轮取得重大进展：**PARI/GP 2.17.3 与 cypari2 2.2.4 已在纯 MSVC 下移植成功并验证**
  （libpari.dll + pari.lib + cypari2 扩展；factor/isprime/zeta/ellinit 等计算正确），
  详见 [native/docs/PARI与cypari2纯MSVC移植报告.md](native/docs/PARI与cypari2纯MSVC移植报告.md)；
  第 10 轮进一步把 PARI 接入 Sage：GMP 内核重建、消费方头文件改为显式 64 位类型、
  Sage 启用 cypari2 并恢复 PARI 转换分支；Sage 中 pari()、is_prime、factor、QQ 多项式分解、
  数域基本运算、zeta 均验证正确，原生自检 21/21。仍阻塞：linbox/givaro 等精确线性代数库。
- 第 11 轮：用 FLINT 实现 LinBox 所需接口（矩阵乘/特征/最小多项式/秩/行列式），
  绕开 linbox/givaro/fflas/iml，matrix_integer_dense 与 matrix_rational_dense 构建成功；
  数域 integral_basis/maximal_order/class_group/unit_group 可用，自检 21/21。
  剩余：gmpxx、eclib、singular、GAP 等。
- 第 12 轮：用 conda-forge MPIR 包的 gmpxx.h/mpir.h + 自写 gmpxx shim 解决 GMP C++ 接口，
  farey_symbol 已构建可导入（自检 21/21）；椭圆曲线仍阻塞于 singular 与 eclib。
- 第 13 轮：启动 Singular 4.4 的 MSVC 移植，采用 conda 自带 clang-cl 19（GNU 扩展 + MSVC ABI）；
  omalloc 组件已移植成功（omalloc.lib，16 个源文件），后续按 libpolys → resources → kernel →
  Singular 解释器 顺序推进。

### 启动

- 双击 `native\启动 SageMath 原生终端.cmd`（桌面快捷方式：SageMath 原生版 终端）
- 双击 `native\运行原生自检.cmd`（桌面快捷方式：SageMath 原生版 自检）
- 文档：`native\docs\README-native.txt`、`native\docs\原生构建报告.md`

### 重要限制（不是“完全体”）

官方对 Windows 原生版的原话是：“Windows support is very experimental and many
features are not working yet. In fact, the Sage prompt is not working at all.”
本机编译结果与之一致，以下功能在原生 Windows 上不可用（根因是上游无 Windows
原生构建，不是本项目配置问题）：

- PARI/GP（cypari2 在 Sage 的 pyproject 中被 `sys_platform != "win32"` 排除）
  → is_prime / prime_range / euler_phi / 代数数域 / 椭圆曲线等功能不可用；
- GAP（上游只有 Cygwin 构建）→ 群论不可用；
- Maxima/ECL（无原生 Windows 构建）→ 积分、极限、解方程不可用；
- 完整 Singular（本地只编译了 factory 子库）；
- NTL / LinBox / fflas-ffpack / givaro / iml / m4rie / eclib / lcalc / ppl 等
  （conda-forge 无 win-64 包或 ABI 不兼容）。

结论：**“完全体”无法在原生 Windows 上实现**。本地编译版能满足“不用虚拟机”
但没有完整数学功能；如需完整功能，只能用方案 B（虚拟机运行官方完整发行版）。

---

## 方案 B：虚拟机 + 官方完整发行版（此前交付，功能完整）

- SageMath 10.9 完整标准发行版：GAP 4.15.1、PARI/GP 2.17、Maxima、Singular、
  FLINT、NTL、JupyterLab 4.5.7 等，运行于 Ubuntu 22.04 虚拟机（VirtualBox 6.1.50）。
- Windows 侧双击启动器即可进入 SageMath 终端 / JupyterLab Notebook / Shell，
  支持保存状态秒开、一键自检、状态查看、关机。
- 入口：[dist/SageMath-Windows/README.txt](dist/SageMath-Windows/README.txt)
- 文档：[使用手册](dist/SageMath-Windows/docs/使用手册.md)、
  [功能清单与验证](dist/SageMath-Windows/docs/功能清单与验证.md)、
  [技术说明](dist/SageMath-Windows/docs/技术说明.md)

---

## 两方案对比

| 维度 | A. 本地编译（native/） | B. 虚拟机完整版（dist/） |
| --- | --- | --- |
| 原生 Windows 进程 | 是 | 否 |
| 需 WSL/Cygwin/MSYS2 | 否 | 否 |
| GAP / PARI / Maxima / Singular | 无 | 全部可用 |
| 符号积分、群论、数论 | 不可用 | 可用 |
| 启动速度 | 约 3~5 秒 | 冷启动 40~90 秒 / 保存状态数秒 |
| 磁盘占用 | 约 7.6 GB（环境+源码+工具链） | 约 8 GB |
| 成熟度 | 实验性 | 官方完整发行版，稳定 |

## 目录结构

    sagemath/
    ├── native/                       方案 A：Windows 本地编译（MSVC 2019）
    │   ├── 启动 SageMath 原生终端.cmd  交互式 REPL 启动器
    │   ├── 运行原生自检.cmd            14 项自检
    │   ├── sage_native/                REPL 与自检脚本
    │   ├── miniforge3/                 Python 3.12 + conda-forge 构建环境（约 6.7 GB）
    │   ├── docs/                       README-native.txt、原生构建报告.md、包清单、构建日志
    │   ├── build-sage.bat              重新编译脚本
    │   └── build.log                   最近一次成功构建日志
    ├── dist/SageMath-Windows/         方案 B：虚拟机 + 官方完整发行版（约 7.6 GB）
    ├── docs/                          可行性报告、构建日志（虚拟机方案）
    ├── build/                         虚拟机方案重建材料与缓存
    └── README.md                      本文件

另：本地编译的 Sage 源码与构建产物位于 `D:\sn\sage-10.10`，MSVC C11 垫片位于
`D:\sn\shim`（路径尽量短，规避 Windows MAX_PATH 限制）。这两处请勿移动，
否则 native 版无法运行/重新编译。

## 说明

- 两种方案都**不依赖 WSL/Cygwin/MSYS2**。
- 若坚持“完全体 + 不用虚拟机”，目前没有可行方案（原因见方案 A 的限制与
  [native/docs/原生构建报告.md](native/docs/原生构建报告.md) 第 7 节）。
