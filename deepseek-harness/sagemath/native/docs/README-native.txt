======================================================================
 SageMath 10.10  Windows 原生实验版（本地编译，非虚拟机）
======================================================================

【这是什么】
  这是在 Windows 上用 Microsoft Visual C++ 2019 本地编译出来的
  SageMath 10.10（不经过 WSL / Cygwin / MSYS2，也不是虚拟机）。
  构建方式遵循 SageMath 官方文档 “Building from source / Windows”：
  Visual Studio Build Tools + Miniforge(conda-forge) 依赖 + Meson 构建。

  重要：SageMath 官方对 Windows 的原生支持目前仍是**实验性**的，
  官方文档原话：“Windows support is very experimental and many features
  are not working yet. In fact, the Sage prompt is not working at all.”
  因此本版本是“能编译、能运行部分功能”的实验产物，不是“完全体”。

【怎么启动】
  双击 native\启动 SageMath 原生终端.cmd          （交互式终端）
  双击 native\运行原生自检.cmd                    （21 项自检，21/21 通过）

  也可以手动启动：
    <本目录>\miniforge3\envs\sage-dev\python.exe <本目录>\sage_native\sage_native.py
  REPL 支持 Sage 预处理（例如 2^3、1/3），并自动加载可用的数学命名空间。

【当前可用的功能】（自检 21/21 通过）
  - 任意精度整数/有理数/实数：Integer、Rational、RR
  - 整数因子分解 factor(2024) -> 2^3 * 11 * 23、binomial、Partitions 等
  - 符号表达式：SR('x')、x^2 + 2*x + 1、求导 diff(x^3, x) -> 3*x^2
  - 符号常量：pi、e、I 可加载（I^2 -> -1.000...、sqrt(-1) -> 1.0*I）
  - 初等函数：sin/cos/tan/exp/log/sqrt 等（经 sage.all 导出）
  - 符号绘图：plot(x^2+1, (x,-2,2)).save(...) 可用；多项式因子分解可用
  - 矩阵：matrix([[1,2],[3,4]])、行列式等
  - 有限域：GF(7)(3)^100
  - 组合数学：Partitions(20).cardinality() -> 627
  - 图：Graph([(1,2),(2,3)]).vertices() 等基础运算
  - 列表绘图：list_plot([...]).save('x.png')（见自检生成的 png）
  - 多项式环：PolynomialRing(ZZ, 'x') 可用，(x+1)^3 展开正常
  - NTL 模块：已启用 NTL 11.6 + gf2x，sage.libs.ntl.* 可导入（本轮新增）

【当前缺失/不可用的功能】（根因：上游没有 Windows 原生构建）
  - PARI/GP（cypari2 在 pyproject 中被 sys_platform != "win32" 排除）
    => 依赖 PARI 的整数函数（is_prime、next_prime、prime_range、
       euler_phi、divisors、代数数域、椭圆曲线……）不可用
  - 多项式因子分解：ZZ[x]、QQ[x]（FLINT 多项式类 + sympy 回退）与 GF(p)[x]（FLINT）可用；
    依赖 PARI 的整数因子分解算法仍不可用
  - 符号表达式 plot() 与 list_plot() 均已可用（wrapper_cdf 被跳过，实值绘图正常）
  - GAP（上游只有 Cygwin 构建）=> 群论不可用
  - Maxima / ECL（无原生 Windows 构建）=> 符号积分、极限、解方程不可用
  - 完整 Singular（本地只编译了 factory 子库）
  - NTL / LinBox / fflas-ffpack / givaro / iml / m4rie / eclib / lcalc /
    sympow / ppl 等（无 Windows 原生包）

【和“完全体”的关系】
  本地编译已经成功（本目录），但“完全体”在原生 Windows 上不存在：
  SageMath 依赖的 GAP/PARI/Maxima/完整 Singular 等核心组件根本没有
  Windows 原生构建。若必须“完全体”，只能使用虚拟机方案
  （dist\SageMath-Windows，运行官方 10.9 完整发行版）。

【PARI/GP 与 cypari2 的纯 MSVC 移植（第 10 轮更新）】
  已完成：PARI 2.17.3（GMP 内核）与 cypari2 2.2.4 在纯 MSVC 下编译运行成功，并已接入 Sage。
  Sage 中 pari() 大整数往返、is_prime、factor、QQ 多项式分解、数域基本运算、zeta 均正确；自检 21/21。
  产物：native\pari-msvc\install；用法与验证见 docs\PARI与cypari2纯MSVC移植报告.md。
  注意：尚未接入 Sage 构建（Sage 中 57 个模块引用 cypari2/PARI 头，需进一步适配后重编译）。

【精确线性代数（第 11 轮新增）】
  用 FLINT 实现了 Sage 所需的 LinBox 接口（矩阵乘/特征多项式/最小多项式/秩/行列式），
  并绕开 iml/mod2/modn-float/double：matrix_integer_dense、matrix_rational_dense 已构建。
  整数/有理 dense 矩阵运算、数域 integral_basis/maximal_order/class_group/unit_group 可用；
  自检 21/21。剩余：gmpxx、eclib、singular、GAP 等仍未移植。

【Singular 移植（第 13 轮进行中）】
  采用 clang-cl 19（conda 自带，GNU 扩展 + MSVC ABI）构建 Singular 4.4；
  omalloc 组件已移植成功（omConfig.h 手工生成、表生成器运行、16 个源文件编译、omalloc.lib 产出）；
  后续：libpolys → resources → kernel → Singular 解释器 → 接入 Sage。

【文件结构】
  native\启动 SageMath 原生终端.cmd      启动器（交互式）
  native\运行原生自检.cmd                自检（18 项）
  native\sage_native\sage_native.py      REPL 主程序
  native\sage_native\native_selftest.py  自检脚本
  native\miniforge3\envs\sage-dev        Python 3.12 + 构建依赖（约 7.2 GB）
  native\docs\                          构建报告、全包强制构建评估、验证矩阵、conda 包清单
  native\build-sage.bat                  重新编译脚本
  native\build.log                       最近一次编译日志
  D:\sn\sage-10.10                       SageMath 源码 + 构建产物（约 1.0 GB）
  D:\sn\shim                             为 MSVC 19.29 补充的 C11 头文件

【磁盘占用与清理（2026-11-30 晚）】
  已删除 conda 包缓存 native\miniforge3\pkgs（原约 9 GB、401 个包）。
  注意：conda 用硬链接把缓存中的文件链接到环境里，所以删除缓存后
  实际释放的物理空间远小于 9 GB；环境本身必须保留。
  当前主要占用：
    native\miniforge3\envs\sage-dev   约 7.2 GB
    native\miniforge3 基础部分         约 0.5 GB
    D:\sn\sage-10.10（源码+构建产物）   约 1.0 GB
    native\downloads（安装包缓存）      约 0.2 GB
    dist\SageMath-Windows（虚拟机方案） 约 8.9 GB（如不再需要可删除）

【重建/迁移】
  - 环境依赖固定路径：请勿移动 native\miniforge3 和 D:\sn\sage-10.10。
  - 重新编译：在 native 目录运行 build-sage.bat。
  - 详细步骤、补丁清单、验证结果见 docs\原生构建报告.md。
  - 关于改用 MinGW-w64 工具链重建全部包的尝试与结论，见
    docs\MinGW路线尝试报告.md（PARI 的 LLP64/ABI 限制使方案 B 不可行）。
  - 纯 Visual Studio 约束下的移植结果与逐包可行性，见
    docs\纯VisualStudio移植报告.md。
  - “所有包强制 Windows 构建”的可行性、逐包结论与证据见
    docs\全包强制构建评估.md（结论：MSVC 下无法全部构建，原因见该报告）。

  SageMath 10.10 · MSVC 19.29 (VS2019 16.11) · Python 3.12.13
  构建日期 2026-11-30
======================================================================
