# Mini-HPC — 学习路线与进度

> 从基础 MPI 通信出发，逐步实现、验证和优化一个独立的小型并行流体求解器。

**当前进度（2026-12-19）：Lesson 3.2 已验收；3.3 四进程非周期交换通过，周期与单进程边界待补验；开始 Lesson 3.4 — 1D Shallow Water Equation。**

## 学习与验收约定

- 每节课先明确计算任务和新概念，再提供最小代码框架，由学习者完成核心实现。
- 尽量每次只引入一类新难点；先验证正确性，再优化性能。
- 每节课通过代码检查和相应运行结果验收后，将对应任务改为 `[x]`。
- 每章综合项目用于检验能否独立组合前面学到的知识。
- 数值求解器应比较串行与并行结果；性能优化必须保留正确性基准。
- 本仓库仅包含独立实现的教学代码、公开知识与自建算例。不得提交第三方非公开源码、内部数据、参数配置或其他未获授权的材料。

状态说明：`[x]` 已验收；`[ ]` 未验收；**IN PROGRESS** 当前课程。

## Chapter 1 — MPI Getting Started

目标：理解 SPMD（Single Program, Multiple Data）与 MPI 进程模型。

- [x] **1.1 Hello MPI** — 编译、启动多个 MPI 进程；使用 `MPI_Init`、`MPI_Finalize`、`MPI_Comm_rank`、`MPI_Comm_size`。
  - 验收：各进程能输出自身 rank 与通信域大小。
  - 代码：[`src/hello.cpp`](src/hello.cpp)。
  
## Chapter 2 — Point-to-Point Communication

目标：理解进程间数据传输、消息匹配、阻塞通信及基本拓扑。

- [x] **2.1 Send and Receive** — `MPI_Send`、`MPI_Recv`，消息的来源、目标、类型、数量和 tag。
  - 验收：两个进程成功交换数据。
  - 代码：[`src/communication.cpp`](src/communication.cpp)。
- [x] **2.2 Ring Communication** — 周期性进程拓扑、取余运算、缓冲与死锁、`MPI_Sendrecv`。
  - 验收：四个进程均收到左邻居的 rank。
  - 代码：[`src/ring.cpp`](src/ring.cpp)；运行记录：[`ring.out`](ring.out)；验收提交：[`b15b011`](../../commit/b15b01194a2f70cb1128574a7d1ded4805d6b44c)。
  - 扩展测试：1、2、8 进程（建议执行，尚未记录结果）。

## Chapter 3 — Domain Decomposition & Ghost Cells

目标：从交换标量过渡到真实的一维网格并行计算。

- [x] **3.1 Array Communication** — C++ 连续数组、指针与 MPI count。
  - 练习：`src/ring_array.cpp`，每个进程向右发送 3 个整数，从左接收 3 个整数。
  - 验收：四个进程分别收到正确的左邻居数组。
  - 已通过源码检查与四进程运行日志验收；修复数组越界。代码：[`src/ring_array.cpp`](src/ring_array.cpp)；运行记录：[`ring_array.out`](ring_array.out)；验收提交：[`f306b3c`](https://github.com/Tommy-Alkyne/Mini-HPC/commit/f306b3c658a5549fdef57088e08c854f457b8742)。
  - 可选改进：使用 `N` 作为 MPI count，直接传入数组名。
- [x] **3.2 One-dimensional Domain Decomposition** — 全局网格数、局部网格数、起始偏移、全局坐标；先假设网格数能够整除进程数。
  - 练习：将一个长度为 20 的全局数组分配到四个进程，每个进程只保存自己的 5 个物理元素。
  - 验收：各进程覆盖正确的全局索引范围，无重复、无遗漏。
  - 已通过 17 个网格、4 个进程的非整除划分测试（局部大小 5/4/4/4）。代码：[`src/1d_domain_decomposition.cpp`](src/1d_domain_decomposition.cpp)；运行记录：[`decomp.out`](decomp.out)；提交：[`b7a3a67`](../../commit/b7a3a67ec1dd007554ecaf1426e6c68dc7c0f555)。
- [ ] **3.3 Ghost Cell Exchange** — 局部数组两端的 ghost cells；周期边界；向两个方向交换边界元素。
  - 练习：为上一节的局部数组增加两个 ghost cells，使用两次 `MPI_Sendrecv` 完成交换。
  - 验收：所有物理元素保持不变，左右 ghost cells 与相邻子域的边界元素一致，含单进程情形。
  - 四进程非周期交换验收通过：[`src/ghost_cell.cpp`](src/ghost_cell.cpp)，[`ghost_cell.out`](ghost_cell.out)，提交 [`87428a4`](../../commit/87428a44c98d1582077c71543e2601e42ad8f083)。单进程判断应检查 `size == 1` 而非 `N == 1`；周期边界与单进程测试在 3.4 中补验。
- [ ] **3.4 Final Project: 1D Shallow Water Equation — IN PROGRESS** — 将提供的串行有限体积求解器改造成 MPI 版本。
  - 串行参考：[`src/shallow_water.cpp`](src/shallow_water.cpp)，保持不变。
  - MPI TODO 练习：[`src/shallow_water_mpi.cpp`](src/shallow_water_mpi.cpp)。提供数值通量、全局 CFL 与质量统计辅助函数；核心区域分解、周期 halo 交换、时间推进与输出由学习者补全。
  - 分步任务：
    - [ ] 初始化 MPI，分配局部数组，正确设置全局坐标与初始条件。
    - [ ] 传输每个边界网格的两个守恒变量；显式打包数组，避免假设结构体内存布局。
    - [ ] 在每个时间步计算通量前更新 ghost cells。
    - [ ] 处理 CFL 检查与并行输出，避免多个进程写同一文件或某个进程单独退出。
    - [ ] 比较 1、2、4 进程的最终解与串行基准，检验周期边界下的总质量守恒。
  - 验收：不同进程数得到数值一致的结果（允许合理的浮点误差），正常结束；保存可复现的测试命令和结果。

## Chapter 4 — Parallel Numerical Methods & Collective Communication

目标：理解集体通信、数值验证以及更一般的网格划分。

- [ ] **4.1 Collective Communication** — `MPI_Bcast`、`MPI_Reduce`、`MPI_Allreduce`、`MPI_Gather` / `MPI_Gatherv`；从全局统计量入手。
  - 验收：所有进程对全局最大值、总和等统计量得到正确结果，并可汇总局部数组。
- [ ] **4.2 1D Heat Equation** — 显式有限差分、扩散稳定性条件、周期与固定边界、解析解验证。
  - 验收：使用正弦初值等有解析解的算例，比较串并行结果并验证误差随网格加密下降。
- [ ] **4.3 General Domain Decomposition** — 非整除划分、局部索引与全局索引转换；非周期边界与 `MPI_PROC_NULL`。
  - 验收：支持网格数不能整除进程数的情况，且不丢失或重复网格；正确处理物理边界。
- [ ] **4.4 Two-dimensional Decomposition** — 二维网格、行列内存布局、Cartesian communicator、面与角点通信；先打包再了解 MPI 派生数据类型。
  - 验收：用带全局坐标标记的二维数组验证所需 halo 数据。
- [ ] **4.5 Final Project: 2D Heat Equation** — 将二维扩散方程并行化，使用多个二维进程布局。
  - 验收：与串行参考解一致，解析算例误差及边界条件正确。

## Chapter 5 — Lattice Boltzmann Method: D2Q9-BGK

目标：从独立的二维 LBM 实现理解流体求解器的计算与通信结构。

- [ ] **5.1 Serial D2Q9-BGK** — 离散速度、权重、平衡分布函数、宏观变量、松弛时间与黏度。
  - 验收：均匀静止流场保持稳定，质量守恒。
- [ ] **5.2 Collision & Streaming** — 碰撞与迁移的实现、双缓冲、周期边界。
  - 验收：分阶段测试 collision 与 streaming，并能解释跨网格的数据依赖。
- [ ] **5.3 Physical Validation** — Poiseuille flow 或 Taylor–Green vortex；边界条件、误差、低 Mach 数限制。
  - 验收：对照解析解进行定量验证。
- [ ] **5.4 MPI D2Q9** — 二维区域分解、分布函数 halo exchange、跨子域 streaming。
  - 验收：不同进程数与串行结果一致。
- [ ] **5.5 Final Project: Parallel 2D LBM** — 完整二维并行流体求解器、CSV 或 VTK 输出。
  - 验收：可复现实例、数值验证、基本性能记录。

## Chapter 6 — Three-dimensional LBM: D3Q19-BGK

目标：将二维求解器扩展到三维，处理三维网格及分布函数通信。

- [ ] **6.1 Serial D3Q19** — 三维离散速度集、数组索引、边界处理。
  - 验收：静止流场、质量守恒与三维基准算例。
- [ ] **6.2 3D Cartesian Decomposition** — 三维进程拓扑、面与边通信、周期和非周期边界。
  - 验收：使用人工标记的三维网格验证 halo 交换。
- [ ] **6.3 Parallel D3Q19** — 分布函数通信、局部碰撞和迁移、全局统计。
  - 验收：多个进程拓扑与串行结果一致。
- [ ] **6.4 Final Project: Parallel 3D LBM** — 可独立运行的三维并行流体求解器。
  - 验收：通过三维物理算例、守恒检查和并行一致性测试；输出可用于可视化。

## Chapter 7 — HPC Performance & Scientific Software Engineering

目标：能够定位真实性能瓶颈，定量评估优化收益；这些工具也可在前面章节按需提前引入。

- [ ] **7.1 Build, Debug & Testing** — 编译参数、警告、调试器、sanitizer、自动化回归测试与可复现构建。
- [ ] **7.2 Memory & Cache** — 内存连续性、stride、cache locality、AoS 与 SoA、内存带宽。
- [ ] **7.3 Profiling & Scaling** — `MPI_Wtime`、分阶段计时、strong/weak scaling、speedup 与 parallel efficiency。
- [ ] **7.4 Nonblocking MPI** — `MPI_Isend`、`MPI_Irecv`、`MPI_Waitall`、通信与计算重叠；比较同步与异步实现。
- [ ] **7.5 Communication Optimization** — 消息大小、延迟、带宽、减少冗余传输；根据 stencil 选择必要通信数据。
- [ ] **7.6 OpenMP & Hybrid Parallelism** — 线程、数据共享、reduction、race condition、false sharing、MPI + OpenMP。
- [ ] **7.7 HPC Execution** — Slurm 作业脚本（有集群环境时）、进程/线程绑定、NUMA 基础及资源使用。
- [ ] **7.8 Final Project: Performance Report** — 对已验证的流体求解器实施有基准的优化。
  - 验收：每项优化前后均通过回归测试；记录硬件、编译参数、运行配置、耗时和性能图表，解释瓶颈及收益。

## Chapter 8 — Immersed Boundary Method & Discrete Element Method

目标：基于独立教学模型将流体求解器扩展为简单颗粒流求解器。

- [ ] **8.1 Rigid-body Dynamics** — 质点/刚体的平移与转动、力与力矩、时间积分。
  - 验收：自由落体、恒定力等有参考解的算例。
- [ ] **8.2 Immersed Boundary Method (IBM)** — Eulerian 网格、Lagrangian markers、离散 delta、插值与力扩散、直接强制法。
  - 验收：固定边界的无滑移误差与流体受力检查。
- [ ] **8.3 Parallel IBM** — 跨子域的 marker 数据、插值 stencil、力贡献累加；粒子所有权的基础概念。
  - 验收：边界跨越 MPI 子域时，与串行算例保持一致。
- [ ] **8.4 Discrete Element Method (DEM)** — 线性弹簧阻尼、接触检测、恢复系数、摩擦、时间步长。
  - 验收：干碰撞的动量守恒、恢复系数及时间步收敛测试。
- [ ] **8.5 Parallel Particle Dynamics** — 邻居搜索、粒子所有权迁移、幽灵粒子与接触力交换。
  - 验收：粒子跨子域迁移与跨域接触均正确，无遗漏或重复计数。
- [ ] **8.6 Coupled LBM–IBM–DEM** — 流固双向耦合与时间推进；先单颗粒，再双颗粒。
  - 验收：单颗粒参考算例、跨域运动与接触测试、串并行一致性。
- [ ] **8.7 Final Project: Mini Particle-laden Flow Solver** — 集成独立的并行流体、浸没边界与颗粒接触模块。
  - 验收：完整文档、公开或自建基准算例、可重复运行、物理正确性与基本性能分析。

## Progress Log

| 日期 | 课程 | 状态 / 记录 |
| --- | --- | --- |
| 2026-11-26 | 1.1、2.1 | 已完成 MPI hello 和基础点对点通信练习 |
| 2026-11-28 | 2.2 | 修复相邻进程取余运算，四进程环形通信通过 |
| 2026-11-28 | 3.4 | 串行浅水方程起始代码已提供，等待后续综合验收 |
| 2026-11-28 | 3.1 | 已验收：修复数组越界，四进程数组环形通信结果正确（`f306b3c`） |
| 2026-11-28 | 3.2 | 开始一维区域分解 |
| 2026-12-19 | 3.2 | 已验收：17 个网格非整除分配至四进程 |
| 2026-12-19 | 3.3 | 四进程非周期 ghost cell 交换通过（`87428a4`）；周期与单进程待补验 |
| 2026-12-19 | 3.4 | 开始 MPI 浅水方程综合项目，TODO 框架已提供 |

本路线为可迭代的学习计划。后续可以根据实际进度增减练习，验收通过后更新对应复选框与 Progress Log。
