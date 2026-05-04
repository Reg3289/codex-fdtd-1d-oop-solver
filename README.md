# 1D FDTD OOP Solver

一个用 C++17 写的一维 FDTD（Finite-Difference Time-Domain，时域有限差分）电磁仿真示例。项目用面向对象方式组织网格、光源、器件、PML 吸收边界和仿真主循环，当前示例用于观察 Fabry-Perot 腔在高斯脉冲激励下的电场响应。

![Probe Ez response](assets/fdtd_probe_trace.svg)

上图是当前示例运行后两个探针记录到的 `Ez` 电场随时间变化结果。蓝线和红线分别对应两个探针位置，图像由导出的 `fdtd_probes_results.csv` 生成。

## 当前能力

- 一维 Yee 网格场更新，包含 `Ez` 电场和 `Hy` 磁场。
- 支持空间变化的相对介电常数 `eps_r`，可描述不同折射率材料。
- 支持 Bragg 光栅和 Fabry-Perot 腔结构。
- 支持 TF/SF 高斯脉冲源和简单单向源。
- 支持左右 PML 吸收边界，降低边界反射。
- 使用 OpenMP 并行更新主场循环。
- 支持两个探针采样，并将结果写出为 CSV。
- 支持基于场能量衰减的 Auto Shutoff 自动停止逻辑。
- 已加入基础参数检查，避免常见的网格、PML、器件、源和探针越界。

## 项目结构

```text
FDTD_1D_OOP_Solver/
├── assets/
│   └── fdtd_probe_trace.svg
├── scripts/
│   └── plot_fdtd_csv.py
├── include/
│   ├── Boundary.h
│   ├── BraggGrating.h
│   ├── Device.h
│   ├── FabryPerotCavity.h
│   ├── Grid1D.h
│   ├── Simulation.h
│   └── Source.h
├── src/
│   └── main.cpp
├── CMakeLists.txt
├── CMakePresets.json
├── .gitignore
└── README.md
```

## 环境要求

任选其一即可：

- Windows + Visual Studio Build Tools 2022，包含 MSVC、CMake、Ninja、Windows SDK 和 OpenMP。
- Windows + MSYS2 UCRT64，包含 `mingw-w64-ucrt-x86_64-gcc`、`cmake`、`ninja`。
- Linux/macOS 上的 C++17 编译器、CMake、Ninja 或 Make，以及 OpenMP。

当前机器已验证：

- MSVC 19.44.35226
- MSYS2 UCRT64 GCC 16.1.0
- CMake 3.31.6-msvc6 / 4.3.2
- Ninja 1.12.1 / 1.13.2

## 快速运行

### Windows：MSVC

先进入 VS 开发者环境：

```powershell
cmd /c "`"C:\BuildTools\Common7\Tools\VsDevCmd.bat`" -arch=x64 && cmake --preset msvc-debug && cmake --build --preset msvc-debug"
```

运行：

```powershell
.\out\build\msvc-debug\fdtd_1D_OOP_Solver.exe
```

### Windows：MSYS2 UCRT64

如果使用本机已安装的 MSYS2：

```powershell
$env:Path = 'C:\msys64\ucrt64\bin;C:\msys64\usr\bin;' + $env:Path
cmake --preset ucrt64-debug
cmake --build --preset ucrt64-debug
.\out\build\ucrt64-debug\fdtd_1D_OOP_Solver.exe
```

### 手动 CMake

```powershell
cmake -S . -B out/build/manual -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build out/build/manual
```

## 输出结果

程序默认会在运行目录生成：

```text
fdtd_probes_results.csv
```

CSV 列含义：

| 列名 | 含义 |
| --- | --- |
| `TimeStep` | FDTD 时间步 |
| `Probe1_Ez` | 第一个探针记录的电场 `Ez` |
| `Probe2_Ez` | 第二个探针记录的电场 `Ez` |

运行仿真后，可以把导出的 CSV 重新画成 README 中的 SVG 图：

```powershell
python .\scripts\plot_fdtd_csv.py --csv .\fdtd_probes_results.csv --out .\assets\fdtd_probe_trace.svg
```

脚本只使用 Python 标准库，不需要安装 `matplotlib`。默认每 20 行取一个点来保持 SVG 文件较小；如果想画得更密，可以降低 `--stride`：

```powershell
python .\scripts\plot_fdtd_csv.py --stride 5
```

当前 `src/main.cpp` 的默认设置：

| 参数 | 当前值 |
| --- | --- |
| 网格长度 | `100000` |
| 最大时间步 | `50000` |
| PML 厚度 | `200` |
| TF/SF 源位置 | `300` |
| 探针位置 | `250`, `700` |
| Fabry-Perot 起点 | `400` |
| 单侧 Bragg 镜长度 | `70` |
| 腔长 | `30` |
| 折射率 | `n_high = 2.0`, `n_low = 1.5` |

## 代码结构

- `Grid1D`：保存 `Ez`、`Hy`、`eps_r` 和预计算更新系数。
- `PML`：将左右吸收边界写入网格更新系数。
- `Source`：光源抽象基类，定义 `injectH()` 和 `injectE()`。
- `TFSFSource`：当前示例使用的 TF/SF 高斯脉冲源。
- `Device`：器件抽象基类。
- `BraggGrating`：将材料分布写成高低折射率周期结构。
- `FabryPerotCavity`：由左右两个 Bragg 反射镜和中间腔组成。
- `Simulation`：负责主时间循环、场更新、源注入、探针采样、CSV 输出和自动停止判断。

## 已知限制

- 当前还是一维标量场示例，不是二维/三维通用电磁求解器。
- 材料模型只覆盖静态相对介电常数，尚未支持色散、损耗、非线性或各向异性材料。
- 探针数量目前固定为两个。
- 仿真参数仍主要写在 `src/main.cpp`，尚未接入配置文件或命令行参数。
- 还没有单元测试和数值回归测试。

## 下一步计划

1. 将 `Simulation::run()` 拆分为场更新、探针记录、停止准则和文件输出几个小函数。
2. 把探针扩展成可配置的多探针列表。
3. 增加命令行参数或 JSON/TOML 配置文件，避免修改源码才能改变仿真。
4. 增加基础测试：参数校验、Bragg 材料分布、PML 边界写入、CSV 输出行数。
5. 在 CSV 绘图脚本中增加频谱、峰值、到达时间等简单指标。
