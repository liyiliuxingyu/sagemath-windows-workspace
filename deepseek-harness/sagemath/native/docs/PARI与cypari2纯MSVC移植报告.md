# PARI/GP 与 cypari2 的纯 Visual Studio 移植报告

日期：2026-12-01（第 9 轮）
目标：按用户指定的三步，把 PARI/GP 与 cypari2 移植到纯 MSVC 工具链（不使用 MinGW/WSL/Cygwin/MSYS2）。

## 1. 结果摘要

**移植成功，并已实际运行验证。**

- PARI 2.17.3 用 MSVC 19.29 编译成 **libpari.dll**（导出 6818 个函数 + 229 个数据符号，共 7047 个），
  并生成 MSVC 导入库 pari.lib。
- cypari2 2.2.4 用 MSVC 编译成功，链接到我们自建的 pari.lib，可在 conda 的 Python 3.12 中导入并计算：
  - 2+2 = 4
  - 2^100 = 1267650600228229401496703205376
  - factor(20241234) = [2, 1; 3, 2; 13, 1; 86501, 1]
  - isprime(2^127-1) = 1
  - sqrt(2) = 1.41421356237310
  - zeta(2) = 1.64493406684823
  - ellinit([1,2,3,4,5]).disc = -10351
  - quadgen(5) = w

独立测试程序（C 语言，直接链接 libpari.dll）也同样验证了 pari_init、gadd、gpow、factor、isprime、
gsqrt、gzeta、ggcd、cvector 等接口。

## 2. 步骤 ①：重写 PARI 的 LLP64 整数与线程/TLS 模型

### 2.1 LLP64 整数模型

PARI 在 64 位 Windows（LLP64，long 为 32 位）上的官方做法是：在 parigen.h 中
`#define long long long`，并在构建前用 config/convertllp64 脚本把源码中的整数常量与格式串改写为 64 位形式。

本次移植按同样思路自行实现（Python 版，作用于全部 .c/.h 源）：

1. 十进制常量：后缀 L/LL 改为 LL；UL/ULL 改为 ULL；
2. 十六进制常量：0x...L 改为 0x...LL；0x...UL 改为 0x...ULL；
3. printf 格式：%ld → %lld，%lu → %llu，%lx → %llx（pari_printf/pari_sprintf 行按原脚本规则除外）。

这一步是必须的：此前测试中 PARI 初始化崩溃的根因就是 GEN 头布局宏（如 LGBITS = (1UL<<56)-1）
在 LLP64 下用 32 位 1UL 计算，得到错误掩码，导致 typ/lg 解析错误；转换后 GEN 头、掩码与常量全部正确。

消费方（cypari2）的处理：

- 使用 MSVC 的 /FI（强制包含）预包含一个头文件：
  1) 先包含 pari/pari.h 与 pari/paripriv.h（此时 long→long long 宏生效，PARI 原型按 64 位声明）；
  2) 再 #undef long，使随后包含的 Python.h 恢复 CPython 的 32 位 long ABI；
  3) Cython 生成的代码在 PARI 原型处按 64 位传参（编译器自动提升），CPython API 处按 32 位，二者互不干扰。
- C++ 消费方暂不支持该宏方式（见第 5 节 Sage 集成待办）。

### 2.2 线程/TLS 模型

MSVC 不能从 DLL 导入线程局部存储（TLS）数据（编译器错误 C2492），而 cypari2 需要引用
avma、pari_mainstack、PARI_SIGINT_block 等全局量。因此本次移植：

- 在 paricfg.h 中**不定义 ENABLE_TLS**，THREAD 宏为空 → 这些全局量变成普通数据；
- 给消费方头文件的 extern 数据声明加 __declspec(dllimport)（构建 PARI 时用 /DPARI_BUILDING_DLL 关闭）；
- 多线程引擎选择 single（PARI_MT_ENGINE = single）。

结果：cypari2 可以正常链接与运行；PARI 运行在单线程模式（对 Sage/cypari2 的常用用法足够）。

## 3. 步骤 ②：用 MSVC 重做 PARI 构建

### 3.1 配置头（手写，代替 POSIX 的 Configure）

生成 paricfg.h：LONG_IS_64BIT、HAS_EXP2/LOG2/RINT/ISATTY/GETENV/SYSTEM/STRFTIME、USE_FTIME、
PARI_MT_ENGINE=single、无 ENABLE_TLS、PARI_VERSION_CODE 等。

生成以下构建期头文件（等价于 PARI Makefile 的规则）：

- parilvl0.h：用 config/genkernel 的等价逻辑从 kernel/none/asm0.h 生成（kernel=none，无汇编）；
- parilvl1.h：tune.h + int.h + level1.h 拼接；
- mpinl.h = parilvl0.h + parilvl1.h；parimt.h = mt/single.h；
- mpker.c：kernel/none 的 mp.c/cmp.c/gcdll.c/halfgcd.c/ratlift.c/invmod.c/gcd.c/gcdext.c/mp_indep.c/add.c 拼接。

### 3.2 源文件与 MSVC 适配

编译 153 个 C 文件：basemath 114、language 17、modules 15、mt 2、systems/mingw 1、graph 2（plotport/plottty）、
kernel/none mpinl.c + 生成的 mpker.c。

MSVC 下的必要修补：

| 问题 | 修补 |
| --- | --- |
| mingw.c 用 const long SZ 作为数组长度（MSVC 非恒定表达式） | 改为 #define SZ 512 |
| lfun.c / plotport.c 中 1./0. 常量除零（MSVC 编译期报错） | 改为 INFINITY |
| bison 生成的 parse.c 在 PARI long 宏生效后才 include stdint.h | 在 parsec.h 之前显式 include stdint.h |
| es.c 使用 POSIX popen/pclose | 对 MSVC 定义 popen=_popen、pclose=_pclose |
| paripriv.h 无 include guard，被预包含/再次包含时重复定义 | 加 #pragma once |
| 头文件 extern 数据无 dllimport（MSVC 消费方引用 __imp_ 符号） | 所有 extern 声明加 PARI_DLLIMPORT（构建 PARI 时为空） |
| parisys.h 的 win32ctrlc 等、paristio.h 的 avma/pari_mainstack、paricom.h 的 gen_0 等 | 同上 |

### 3.3 生成 DLL 与导入库

- 用 dumpbin /symbols 扫描全部 153 个 .obj，收集：
  - SECT + notype () External → 函数；
  - SECT + notype External → 数据；
  - UNDEF + 大小为非 0 的 External → COMMON 数据（如 avma、gen_0、pari_mainstack 等未初始化全局量）。
- 生成 libpari.def（EXPORTS 列表，数据符号加 DATA），共 6818 函数 + 229 数据 = 7047 个导出。
- 链接：link /DLL /MACHINE:x64 /DEF:libpari.def /IMPLIB:pari.lib obj\*.obj advapi32.lib
  → libpari.dll（约 7 MB）+ pari.lib。

### 3.4 验证

- 用 ctypes 直接加载 libpari.dll：pari_init、stoi、gadd、gpow、factor、isprime、GENtostr、pari_close 全部正常。
- 用 C 测试程序链接 pari.lib：2+3、2^100、factor、isprime、sqrt、zeta、ggcd、vec 全部正确。

## 4. 步骤 ③：重新生成 cypari2 绑定并用 MSVC 构建

- 下载 cypari2 2.2.4 源码（meson 构建，支持 Python 3.12）。
- 让 meson 指向我们的 PARI 安装：
  - 头文件：native\pari-msvc\install\include；
  - 库目录：native\pari-msvc\install\lib（pari.lib）；
  - PARI 数据目录：native\pari-msvc\install\share\pari（复用 conda 的 pari.desc 等数据，版本 2.17.3 一致）；
  - GMP 依赖指向 conda 的 MSVC 版 gmp.lib（cypari2 链接时需要）。
- cypari2 的 autogen 在构建时读取 pari.desc 重新生成绑定（auto_paridecl.pxd 等），与我们的 PARI 2.17.3 匹配。
- 编译：MSVC + /FI 预包含（处理 long 宏）+ stdalign/stdnoreturn/stdatomic 垫片 + 全部 extern 数据 dllimport。
- 链接：链接我们的 pari.lib 和 gmp.lib → 9 个 cypari2 扩展模块 + 测试模块全部生成。
- 安装：meson install 到 conda env 的 site-packages/cypari2。

验证输出（final_test.log）：

    import OK
    2+2 = 4
    2^100 = 1267650600228229401496703205376
    factor = [2, 1; 3, 2; 13, 1; 86501, 1]
    isprime = 1
    sqrt2 = 1.41421356237310
    zeta2 = 1.64493406684823
    ellinit = -10351
    quadgen = w

## 5. 使用方式与当前限制

### 5.1 使用方式

- 运行前确保 libpari.dll 可被找到：
  - 在 Python 中调用 os.add_dll_directory(r'...\native\pari-msvc\install\bin')，或
  - 把 libpari.dll 复制到 Python 解释器目录（python.exe 同目录），或
  - 复制到系统 DLL 搜索路径。
- 然后：

    import cypari2
    from cypari2 import Pari
    p = Pari()
    print(p('factor(20241234)'))

### 5.2 限制

- 使用 kernel=none（通用 C 内核），没有 GMP/x86_64 汇编内核，性能低于官方构建；后续可改用 GMP 内核（需 GMP 的 MSVC 构建，conda 已有）。
- 全局量为非 TLS（单线程模式）；与 Sage/cypari2 的普通用法兼容。
- cypari2 目前通过 /FI 预包含方式处理 long 宏；C++ 消费者（Sage 的部分模块）尚需单独适配。

### 5.3 下一步：接入 Sage（纯 MSVC）

尚未完成 Sage 构建的接入，原因是：

1. Sage 中有 57 个 Cython/C++ 模块引用 cypari2 或 PARI 头文件（padics、matrix、number_field 等）；
2. 这些模块中相当一部分按 C++ 编译，而 PARI 的 #define long long long 宏在 C++ 模式下会破坏关键字；
3. 需要在 cypari2 的 pxd 或 Sage 的 meson 中做区分处理（例如让 cypari2 types.pxd 不再 include pari.h，
   或为 C++ 模块提供专门的兼容头），然后整体重编译 Sage（预计约 1 小时）。

这是把 PARI 能力真正带进 Sage 的下一步工作。

## 6. 产物位置

| 内容 | 位置 |
| --- | --- |
| PARI 头文件、pari.lib、libpari.dll、share/pari 数据 | native\pari-msvc\install\ |
| 构建脚本与驱动（driver_dll.py、build_dll.bat、build_cypari2.bat） | native\pari-msvc\scripts\ |
| 验证测试脚本 | native\pari-msvc\scripts\test_cypari2c.py |
| 构建日志（PARI DLL、cypari2） | native\pari-msvc\scripts\*.log |
| cypari2 源码（已打补丁） | D:\sn\pariport\cypari2\cypari2-2.2.4 |
| PARI 源码（已转换/打补丁） | D:\sn\pariport\pari-2.17.3 |

## 7. 与用户三步的对应关系

| 用户要求 | 完成情况 |
| --- | --- |
| ① 重写 PARI 的 LLP64 整数与线程/TLS 模型 | 完成：常量/格式串 64 位转换；long 宏仅限 PARI 头 + 消费方预包含/undef；禁用 TLS，改为普通数据 + dllimport；单线程引擎 |
| ② 用 MSVC 重做 PARI 构建 | 完成：手写 paricfg、kernel=none、153 个源文件编译、DEF 导出（函数+COMMON 数据）、libpari.dll + pari.lib，ctypes/C 程序验证通过 |
| ③ 重新生成 cypari2 绑定（long→显式 64 位类型） | 完成：autogen 按我们的 PARI 2.17.3 重新生成绑定；MSVC 编译链接通过；cypari2 计算验证通过 |

---

## 8. 第 10 轮续：GMP 内核与 Sage 接入（2026-12-01 晚）

在最初三步完成后，继续把 PARI 真正接入 Sage，并修正了一个关键设计问题。

### 8.1 内核从 kernel=none 切换到 kernel=gmp

第一版使用 PARI 的 kernel=none（纯 C 通用内核）。该内核的 t_INT 内部字序与 PARI 的
gmp 内核相反（MSW 在 x+2，LSW 在末尾），而 Sage 的 convert_gmp / cypari2 的转换代码
按 gmp 内核布局直接读写 int_LSW/int_MSW，导致大整数转换出现乱码（表现为 65 位以上的
整数转换结果错误）。

解决：改为 kernel=gmp 重新构建 PARI：

- parilvl0.h 仍由 kernel/none/asm0.h 生成（通用 C 的 addll/mulll 等）；
- parilvl1.h = kernel/gmp/tune.h + kernel/gmp/int.h + kernel/none/level1.h；
- mpker.c = kernel/gmp/mp.c + none/cmp.c + none/gcdll.c + none/halfgcd.c + none/ratlift.c
  + none/invmod.c + kernel/gmp/gcd.c + kernel/gmp/gcdext.c + none/mp_indep.c + none/add.c；
- 153 个源文件重新编译，链接 gmp.lib；libpari.dll 依赖 libgmp-10.dll。

### 8.2 消费方头文件：显式 64 位类型（去掉 long 宏）

此前用 PARI 的 #define long long long + /FI 预包含方式给 C/C++ 消费方。该方式在
C++ 模块中会把 PARI 宏泄漏进 NTL/标准库头文件，导致编译错误；并且部分宏（如 signe）
在 #undef long 之后按 32 位 long 求值，造成符号/高位丢失。

本轮改为生成"显式 64 位类型"的消费方头文件（install/include/pari）：

1. 删除 #define long long long；
2. #define ulong pari_ulong 改为 typedef pari_ulong ulong;
3. 文中所有 long 类型 token 改写为 long long（先保护已有的 long long 避免重复）。

这样消费者（cypari2、Sage 模块）看到的原型、宏、typedef 全部是显式 64 位，无需任何
预包含技巧，C 和 C++ 都能直接 include；消费方自己的 long 仍是 32 位，互不干扰。

### 8.3 Sage 接入

- Sage 的 Windows meson 分支启用 cypari2（import 检查 + find_library('pari')）；
- 30 个包含 pari/pari.h 或 cypari.h 的 Sage 模块重新编译；
- 恢复此前为纯 MSVC 禁用 PARI 的转换分支：polynomial_template.pxi、
  polynomial_rational_flint.pyx、polynomial_integer_dense_flint.pyx、polynomial_gf2x.pyx，
  并在 polynomial/meson.build 中恢复 cypari2 依赖；
- 修复 Sage 的 PARI<->GMP 转换：convert_gmp.pyx 使用 sizeof(ulong) 和 mpz_sizeinbase
  计算 PARI 词数（原来 sizeof(long) 在 LLP64 下是 4 字节，导致转换损坏）；
- 修复 convert_sage.pari_is_prime：mpz_get_ui 在 LLP64 下返回 32 位，改用 PARI 的 isprime；
- convert_sage_real_mpfr.pyx 的 wordsize 从 sizeof(long)*8 改为 sizeof(ulong)*8；
- sage/all.py 补充 x、y、z 符号变量（gen_to_sage 通过 sage_eval 需要）。

### 8.4 验证结果（见 native/pari-msvc/scripts/sage_pari_verification.log）

cypari2：2+2、2^100、factor(20241234)、isprime(2^127-1)、大整数往返、zeta(2) 全部正确。

Sage：

- pari(5) 与 pari(2^127-1) 大整数往返正确；
- is_prime(2^61-1)、is_prime(2^127-1) 正确；
- factor(20241234)、QQ 上多项式 factor(x^2-1) 正确；
- NumberField(x^2-5) 创建、判别式、生成元运算、范数正确；
- pari('zeta(2)') 正确；
- 原有原生自检恢复 21/21 通过（此前因 PARI 转换分支禁用而 factor QQ 失败）。

### 8.5 仍然阻塞的部分

1. **精确线性代数**：matrix_integer_dense 等模块依赖 linbox/givaro/fflas/iml，这些库
   没有 win-64 MSVC 构建，目前缺失；因此 elliptic curves、数域整基（maximal_order /
   integral_basis）等会失败或栈溢出。需要先移植 linbox 栈（大型工程）。
2. singular、GAP 等仍未移植，相关模块保持跳过。
3. polynomial_zz_pex（需要 givaro）等少数模块未构建。

### 8.6 产物与脚本

- native/pari-msvc/install：GMP 内核的 libpari.dll、pari.lib、gmp.lib、libgmp-10.dll、
  显式 64 位的 include/pari 头文件；
- native/pari-msvc/scripts：build_gmp.bat、driver_gmp.py、build_cypari2.bat、
  sage_pari_verification.log、cypari2_gmp.log 等；
- Sage 源码中的本地补丁见 8.3 列表（源文件位于 D:\sn\sage-10.10\src）。
