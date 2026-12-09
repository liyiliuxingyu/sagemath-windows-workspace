# 纯 Visual Studio 移植报告（不用 MinGW）

日期：2026-12-01（第 8 轮）
约束：**只用 Microsoft Visual Studio (MSVC) 工具链**，不使用 MinGW / WSL / Cygwin / MSYS2。

## 1. 本轮结果（先说结论）

在纯 MSVC 工具链下，原生 Windows SageMath 10.10 的可用功能本轮继续扩大，
自检从 18 项增加到 **21 项，全部通过**。本轮新解锁：

- **符号 plot() 可用**（此前因缺少 wrapper_cdf 和 Singular 相关导入而失败）；
- **多项式因子分解可用**：ZZ[x] / QQ[x] 通过 FLINT 多项式类 + sympy 回退实现，
  GF(p)[x] 使用 FLINT；
- **修复了 category / 深层导入系统的若干 Windows 问题**（Singular 单例、
  Sequence 中对 Singular 相关模块的过早导入等）；
- NTL + gf2x 保持可用。

以下包在纯 MSVC 下仍无法构建（原因与工作量见第 3 节）：
PARI/GP、GAP、Maxima/ECL、完整 Singular、LinBox、fflas-ffpack、givaro、
iml、m4rie、eclib、lcalc、sympow、ppl。

本轮已按新约束**删除了前几轮的 MinGW 工具链与试验产物**（D:\sn\mingw64 等），
build-sage.bat 也不再引用 MinGW。

## 2. 本轮具体修改（全部 MSVC）

### 2.1 符号 plot() 修复

| 文件 | 修改 |
| --- | --- |
| src/sage/ext/interpreters/meson.build | 移除 wrapper_* 扩展对 cypari2 的依赖；跳过 wrapper_cdf（其解释器使用 C99 complex，MSVC 不支持） |
| src/sage/plot/misc.py | 将 wrapper_cdf 的导入改为可选；没有 cdf 时回退到其他 fast-callable 包装 |
| src/sage/interfaces/singular.py | 模块级 singular = Singular() 改为 try/except，缺少 Singular 时置 None |
| src/sage/structure/sequence.py | 对 multi_polynomial_ring / multi_polynomial_sequence 等 Singular 相关导入加 ImportError 回退 |

### 2.2 多项式因子分解（FLINT + sympy 回退）

| 文件 | 修改 |
| --- | --- |
| src/sage/rings/polynomial/meson.build | polynomial_rational_flint / integer_dense_flint / zmod_flint / gf2x 去掉 cypari2 依赖（integer 增加 mpfi）；polynomial_zz_pex 仍跳过（需要 givaro） |
| src/sage/rings/polynomial/polynomial_template.pxi | 去掉 cypari2 的 cimport 与 PARI 分支 |
| polynomial_rational_flint.pyx / polynomial_integer_dense_flint.pyx / polynomial_gf2x.pyx | 去掉 cypari2 cimport；PARI 导入改为可选 |
| polynomial_integer_dense_flint.pyx 的 factor() | 原 NTL/PARI 后端在 Windows 上不可用，改用 sympy.factor_list |
| src/sage/rings/rational_field.py 的 _factor_univariate_polynomial() | PARI 不可用时回退 sympy |

### 2.3 深层 category / 导入系统

根因是若干模块在导入时**急切地初始化 Singular / 多项式理想子系统**；
在缺少 Singular 的纯 MSVC 构建中会抛出 FeatureNotPresentError / ModuleNotFoundError。
本轮通过可选导入修复了这条链路（见 2.1 的后两项），使 Sequence、Factorization、
plot、多项式运算等不再依赖 Singular 是否存在。

## 3. 各包纯 MSVC 可行性（用户点名清单）

| 包 | 纯 MSVC 可行性 | 说明 / 证据 |
| --- | --- | --- |
| NTL | 可行，已启用 | conda-forge NTL 11.6 + gf2x 是 MSVC 构建；Sage meson 已改为同时链接 gf2x |
| PARI/GP | 不可行（需要移植 PARI 本身） | conda-forge 的 win-64 PARI 是 MinGW/GCC 构建（paricfg.h: amd64 running mingw, GCC 14.3.0）；其头文件用 #define long long long 适配 LLP64；MSVC 无法导入 DLL 中的 TLS 数据（编译器错误 C2492：具有线程存储持续时间的数据可能没有 DLL 接口）。cypari2 依赖 pari_mainstack / avma / PARI_SIGINT_* 等 TLS 全局量，因此即使绕过头文件，链接也不可能通过 |
| GAP | 不可行 | 上游只提供 Cygwin 构建（gap-system/gap#4157），依赖 POSIX fork/pipe/select 等；没有 MSVC 移植版 |
| Maxima / ECL | 不可行 | Maxima 的 Sage 集成需要 ECL 嵌入库 maxima_lib，构建链为 POSIX/autotools；上游没有 MSVC 支持（ECL 在 conda 有 win-64 包，但 Maxima 侧集成仍缺） |
| 完整 Singular | 部分可行 | 已在本地用 MSVC 编译出 factory 子库（Sage 的多项式基础功能使用）；完整 libsingular（数百个 C++ 文件 + autotools/POSIX）没有 MSVC 构建 |
| LinBox / fflas-ffpack / givaro | 不可行 | 无 MSVC 支持；依赖 Unix/autotools 与 GCC 扩展 |
| iml / m4rie / eclib | 不可行（未移植） | 无 conda win-64 包，上游 MSVC 支持缺失；如坚持需要逐个手写 MSVC 构建并打补丁 |
| lcalc / sympow | 不可行 | 除无 MSVC 构建外，还依赖 PARI 头文件（被上一条 PARI 限制阻塞） |
| ppl | 不可行 | 大型 C++/autotools 库，无 MSVC 移植 |

### 3.1 若要真正移植 PARI/GP 到纯 MSVC，需要做的工作

1. 重新配置 PARI 的构建：用 MSVC 编译全部 PARI 源文件（需手写配置头、generic kernel、处理 POSIX 依赖）；
2. 去掉 LLP64 的 long 宏 hack，改为显式的 64 位整型 typedef，并同步修改所有对外 API；
3. 禁用 TLS（或改为 MSVC 可导入的模型），重新生成 cypari2 绑定（long -> int64）；
4. 重新编译并验证 cypari2、Sage 的数域/椭圆曲线/解析数论等模块。

这是上游级别的移植工作（以周/月计），不是本机构建脚本能完成的。

## 4. 验证结果（纯 MSVC）

自检 21/21 通过（native_selftest.py），新增项：

    PASS  symbolic plot                      saved native_selftest_plot2.png
    PASS  factor ZZ (x^2-1)                  (x - 1) * (x + 1)
    PASS  factor QQ (x^2-1)                  (x - 1) * (x + 1)

其它验证：

- plot(x^2+1) 与 plot(sin(x)) 均成功保存 PNG（见 docs\plot_pure.png、docs\plot_sin_pure.png）；
- ZZ[x]、QQ[x]、GF(7)[x] 的多项式因子分解均可用；
- 之前的整数/有理数/符号/矩阵/有限域/组合/图/列表绘图等功能无回退。

## 5. 结论

纯 Visual Studio 工具链下，SageMath 原生 Windows 版已达到本轮可交付的上限：
符号绘图与多项式因子分解这两个大功能已补上，category/导入链的 Windows 问题得到修复。
剩余缺失（PARI/GAP/Maxima/完整 Singular/LinBox 等）不是编译配置问题，
而是这些软件本身没有 MSVC/Windows 原生移植；需要上游级别的移植工程。

---

## 6. 后续进展（第 9 轮）：PARI/GP 与 cypari2 纯 MSVC 移植成功

按用户指定的三步（LLP64 整数/TLS 模型、MSVC 重建 PARI、重新生成 cypari2 绑定），
PARI 2.17.3 与 cypari2 2.2.4 已在纯 MSVC 下移植成功并通过实际计算验证。

- 产物：native\pari-msvc\install（libpari.dll、pari.lib、头文件、share/pari 数据）；
- cypari2 已用 MSVC 编译并安装到 conda env，可 import 并计算 factor/isprime/zeta/ellinit 等；
- 详细过程、技术方案与验证输出见 docs\PARI与cypari2纯MSVC移植报告.md。

尚待完成：把 cypari2 接入 Sage 构建（57 个 Sage 模块引用 cypari2/PARI 头文件，部分为 C++，
需要处理 long 宏与头文件包含方式后整体重编译，预计约 1 小时）。
