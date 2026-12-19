#include <mpi.h>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <algorithm>
#include <string>

using namespace std;

// 数值方法沿用串行参考代码。
// 保持数值方法不变，以便比较串行与 MPI 并行结果。
const double g = 9.81;

struct State {
    double h;  // 水深
    double q;  // 单位宽度流量：h*u
};

State flux(const State& U) {
    return {U.q, U.q * U.q / U.h + 0.5 * g * U.h * U.h};
}

double wave_speed(const State& U) {
    return abs(U.q / U.h) + sqrt(g * U.h);
}

State numerical_flux(const State& L, const State& R) {
    State FL = flux(L), FR = flux(R);
    double a = max(wave_speed(L), wave_speed(R));
    return {
        0.5 * (FL.h + FR.h) - 0.5 * a * (R.h - L.h),
        0.5 * (FL.q + FR.q) - 0.5 * a * (R.q - L.q)
    };
}

// 真实网格：1 ... local_n；幽灵网格（Ghost Cell）：0 和 local_n+1。
// 计算域采用周期边界，因此首尾进程互为邻居。
void exchange_ghosts(vector<State>& U, int local_n, int rank, int size) {
    // TODO 3: 确定周期边界下的左右邻居进程。
    // 同样的公式应当适用于 size == 1 的情况。

    // TODO 4: 将两个真实边界网格的状态分别打包到 double 缓冲区中。
    // 每条消息包含两个 double 类型的数据，顺序为 {h, q}。
    // 调用两次 MPI_Sendrecv 完成交换，再将接收数据解包到左右幽灵网格中。
    // 两个通信方向使用不同的 tag。
    // 不要直接将 State 对象作为 double 数组发送。

    // 完成 TODO 3 和 TODO 4 后，删除下面的占位语句。
    MPI_Abort(MPI_COMM_WORLD, 1);
}

// 本课已提供集体通信辅助函数。
// 每个进程都必须调用此函数，并获得相同的全局计算结果。
double global_max(double local_value) {
    double result = 0.0;
    MPI_Allreduce(&local_value, &result, 1, MPI_DOUBLE, MPI_MAX, MPI_COMM_WORLD);
    return result;
}

double total_mass(const vector<State>& U, int local_n, double dx) {
    double local_mass = 0.0;
    for (int i = 1; i <= local_n; ++i)
        local_mass += U[i].h * dx;
    double mass = 0.0;
    MPI_Allreduce(&local_mass, &mass, 1, MPI_DOUBLE, MPI_SUM, MPI_COMM_WORLD);
    return mass;
}

int main(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const int N = 200;  // 全局真实网格总数
    const double length = 10.0;
    const double dx = length / N;
    const double dt = 0.005;
    const int steps = 200;

    if (size > N) {
        if (rank == 0) cerr << "Need at least one physical cell per rank\n";
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    int local_n = 0;
    int start = 0;  // 第一个真实网格的全局索引（从 0 开始）

    // TODO 1: 计算 local_n 和 start，考虑 N % size != 0 的情况。
    // 复用前面的区域分解练习。

    if (local_n <= 0) {
        if (rank == 0) cerr << "Complete TODO 1 first\n";
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    vector<State> U(local_n + 2), U_new(local_n + 2);
    vector<State> F(local_n + 1);

    // TODO 2: 按照串行求解器的初始条件初始化各真实网格。
    // 网格中心坐标必须根据全局索引（start + i - 1）计算。
    // 初始条件：h = 1 + 0.2*exp(-(x-5)^2)，q = 0。
    for (int i = 1; i <= local_n; ++i) {
        // ...
    }

    const double initial_mass = total_mass(U, local_n, dx);

    for (int step = 0; step < steps; ++step) {
        // TODO 5: 在每个时间步开始时更新幽灵网格。
        // 传入正确的参数，调用 exchange_ghosts 函数。

        // 数值稳定性检查（已提供）。
        double amax = 0.0;
        for (int i = 1; i <= local_n; ++i) {
            if (!(U[i].h > 0.0) || !isfinite(U[i].h) || !isfinite(U[i].q)) {
                cerr << "Invalid state at rank " << rank << ", step " << step << '\n';
                MPI_Abort(MPI_COMM_WORLD, 1);
            }
            amax = max(amax, wave_speed(U[i]));
        }
        if (global_max(amax) * dt / dx > 0.9) {
            if (rank == 0) cerr << "CFL too large at step " << step << '\n';
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        // TODO 6: 计算局部所有网格界面上的数值通量，
        // 包括两端与幽灵网格相邻的界面。
        // 根据 local_n 修改串行代码中的循环范围。

        // TODO 7: 使用串行参考代码中的有限体积更新公式，
        // 仅推进真实网格的状态，然后交换新旧缓冲区。

    }

    const double final_mass = total_mass(U, local_n, dx);
    if (rank == 0) {
        cout << setprecision(16)
             << "Finished at t = " << steps * dt << '\n'
             << "Initial mass = " << initial_mass << '\n'
             << "Final mass = " << final_mass << '\n'
             << "Mass change = " << final_mass - initial_mass << '\n';
    }

    // 每个进程分别写入自己的 CSV 文件，避免多个进程同时写入同一文件。
    ofstream out("shallow_water_mpi_rank_" + to_string(rank) + ".csv");
    if (!out) {
        cerr << "Cannot open output file at rank " << rank << '\n';
        MPI_Abort(MPI_COMM_WORLD, 1);
    }
    out << setprecision(16) << "x,h,u\n";
    for (int i = 1; i <= local_n; ++i) {
        // TODO 8: 输出全局网格中心坐标、水深 h 和流速 u=q/h。
    }

    MPI_Finalize();
    return 0;
}
