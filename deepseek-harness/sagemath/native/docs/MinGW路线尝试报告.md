# MinGW 路线（方案 B）尝试报告

日期：2026-12-01（第 6 轮）
目标：按用户选择，改用 MinGW-w64 工具链重建全部包（仍不使用 WSL / Cygwin / MSYS2 / 虚拟机）。

## 1. 结论（先说结果）

MinGW 工具链已成功安装并验证可以构建 CPython 扩展，但“用 MinGW 重建全部包”依然被一个
PARI 的 LLP64 ABI 限制挡住：PARI 的 Windows 头文件用 #define long long long 把 long 变成
64 位，而 Windows 上的 CPython 使用 32 位 long；任何同时包含 PARI 与 Python 头文件的扩展都
无法编译/正确运行。这不是编译器问题（MSVC 与 MinGW 都一样），而是 PARI 的设计与 CPython 的
ABI 冲突。上游 cypari2 也没有发布 Windows wheel（PyPI 2.2.9 共 19 个文件，0 个 win），
与此一致。

因此：方案 B 无法实现“所有包 Windows 构建”。现有最佳结果仍是 MSVC 原生实验版
（FLINT + mpfi + Singular-factory + NTL），缺失 PARI/GAP/Maxima/完整 Singular/LinBox 等。

## 2. 已完成的 MinGW 工作

### 2.1 工具链

- 下载并解压 winlibs MinGW-w64 GCC 13.2.0（x86_64-ucrt-posix-seh，r8）到 D:\sn\mingw64。
- 工具链为独立便携版，不依赖 MSYS2/Cygwin 运行时；包含 gcc/g++/ar/ld/dlltool/gendef/ninja。
- 验证：gcc --version = MinGW-W64 x86_64-ucrt-posix-seh 13.2.0。

### 2.2 证明 MinGW 能构建 CPython 扩展（成功）

- 用 MinGW gcc 针对 conda-forge 的 Python 3.12（MSVC 构建）编译了一个测试扩展 hellomod.pyd：
  - 包含 <Python.h>，从 python312.dll 生成 MinGW 导入库 libpython312.a
  - 编译/链接成功，import hellomod; hellomod.hello() 返回正常字符串。
- 说明“MinGW 编译器 + MSVC 版 Python”的混用在 C API 层面是可行的（UCRT 兼容）。

### 2.3 cypari2 的 MinGW 构建尝试（编译阶段失败）

步骤与进展：

1. 从 PyPI 下载 cypari2 2.2.4 源码（支持 Python >=3.12，meson 构建）。
2. 为 MinGW 准备依赖：
   - GMP：从 conda-forge m2w64-gmp 提取 gmp.h 与 MinGW 导入库 libgmp.dll.a；
   - PARI：使用 conda-forge pari 2.17.3 的头文件与 MinGW 导入库 libpari.dll.a；
   - Python：用 gendef + dlltool 从 python312.dll 生成 libpython312.a。
3. 编写 meson native file 指定 gcc/g++/ar/cython；修复 cypari2 meson 中的 MSVC 专用假设
（-v 参数、libpari 名称、PARI datadir、pkg-config 缺失等）。
4. meson 配置通过，开始 Cython 编译；随后在 cypari2/convert 等模块失败：
   - pari/parigen.h:19: #define long long long
   - 与 Python 头文件中的 PY_LONG_LONG（long long）叠加后变成 long long long，
     GCC 报错 “'long long long' is too long for GCC”。

根因分析：

- Windows 是 LLP64：long 为 32 位；PARI 需要 64 位整数作为其内部 GEN 的字（word），
  因此 PARI 在 _WIN64 下用宏把源码里的 long 强制替换为 long long；
- 这要求所有包含 PARI 头的翻译单元里 long 都必须是 64 位；
- 但 Windows CPython 的 C API 是按 32 位 long 编译的（PyLong_AsLong 等），
  若把 Python 头也置于该宏下会破坏 Python C API；若只让 PARI 部分用 64 位 long，
  则 Cython 生成的调用原型与 PARI DLL 的 ABI 不一致（参数被截断）。
- 结论：cypari2 在 Windows 上需要 PARI 侧改为显式 64 位类型（typedef），
  并重新生成绑定；这是上游级别的移植工作，无法通过编译器/构建选项解决。

旁证：PyPI 上 cypari2 2.2.9 的 19 个发布文件中没有任何 Windows wheel；
官方 cibuildwheel 配置也只覆盖 Linux/macOS。

## 3. 对其它包的影响

MinGW 无法解决的其余核心包：

| 包 | 原因 |
| --- | --- |
| GAP | 官方只提供 Cygwin 构建，依赖 POSIX pipe/fork 等，MinGW 无法替代 |
| Maxima / ECL | Maxima 的 maxima_lib 需要 ECL 嵌入与 autotools/POSIX 构建流程；ECL 的 Windows 支持也依赖 MSVC 特定构建 |
| Singular（完整） | autotools/POSIX，Windows 支持依赖 MSYS2 工具链；完整移植工作量大 |
| LinBox/fflas-ffpack/givaro/iml/m4rie/eclib/lcalc/sympow/ppl 等 | 无 Windows 原生构建，部分依赖 POSIX/GCC 扩展 |
| PARI/cypari2 | 见 2.3 的 LLP64/ABI 冲突 |

即使全部改用 MinGW 重建 Sage，上述 ABI/移植问题依旧存在，只是把编译器从 MSVC 换成 GCC。

## 4. 本轮环境的意外与修复

- 为获取 MinGW 版 GMP 安装了 conda-forge 的 m2w64-gmp，该旧包触发依赖求解器降级/删除了
  环境中的 pari、gmp、libflint 等，导致原 Sage 环境短暂损坏。
- 已按事先保存的精确包清单（native\docs\conda-packages.txt，370 个 conda 包）重建 sage-dev 环境，
  并补装 ntl/gf2x、重新打上 FLINT 的 MSVC 关键字兼容补丁。
- Sage 已重新编译（构建日志 native\build.log），自检结果见 README-native。
- MinGW 工具链与试验文件保留在 D:\sn\mingw64、D:\sn\mingwlibs、D:\sn\cypari2_src（供后续研究）。

## 5. 最终结论与建议

| 路线 | 可行性 | 结果 |
| --- | --- | --- |
| MSVC 原生（现状） | 可行 | 部分功能；FLINT+mpfi+factory+NTL；无 PARI/GAP/Maxima/完整 Singular |
| MinGW 重建（方案 B） | 编译器可行，但 PARI 等 ABI/移植不可行 | 不能得到“所有包” |
| 虚拟机 + 官方发行版 | 可行 | 完整 SageMath 10.9（GAP/PARI/Maxima/Singular 全有） |
| 长期移植项目 | 可行但以月计 | 需要把 PARI/GAP/Singular/Maxima 等移植到 Windows 原生 ABI |

若目标是“现在就能用完整 SageMath”，虚拟机方案仍是唯一完整解；
若目标是“Windows 原生、尽量多”，当前 MSVC 实验版是可交付的上限。
