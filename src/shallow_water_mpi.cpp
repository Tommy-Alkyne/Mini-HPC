#include <mpi.h>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <algorithm>
#include <string>

using namespace std;

// Numerical method copied from the serial reference.
// Keep it unchanged so we can compare serial and MPI results.
const double g = 9.81;

struct State {
    double h;  // water depth
    double q;  // discharge per unit width: h*u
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

// Physical cells: 1 ... local_n; ghost cells: 0 and local_n+1.
// The domain is periodic, so the first and last ranks are neighbours.
void exchange_ghosts(vector<State>& U, int local_n, int rank, int size) {
    // TODO 3: Determine the left and right neighbours (periodic).
    // The same formulas should work for size == 1.

    // TODO 4: Pack the two real boundary states into double buffers.
    // Each message contains two doubles, in the order {h, q}.
    // Use two MPI_Sendrecv calls, then unpack into the two ghost cells.
    // Use distinct tags for the two directions.
    // Do not send a State object as an array of doubles.

    // Remove this placeholder once TODO 3 and 4 are implemented.
    MPI_Abort(MPI_COMM_WORLD, 1);
}

// A collective helper is provided for this lesson.
// Every rank must call it; every rank receives the same global result.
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

    const int N = 200;  // Global number of physical cells
    const double length = 10.0;
    const double dx = length / N;
    const double dt = 0.005;
    const int steps = 200;

    if (size > N) {
        if (rank == 0) cerr << "Need at least one physical cell per rank\n";
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    int local_n = 0;
    int start = 0;  // Global index (zero-based) of the first physical cell

    // TODO 1: Calculate local_n and start, including N % size != 0.
    // Reuse your domain decomposition exercise.

    if (local_n <= 0) {
        if (rank == 0) cerr << "Complete TODO 1 first\n";
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    vector<State> U(local_n + 2), U_new(local_n + 2);
    vector<State> F(local_n + 1);

    // TODO 2: Initialize physical cells as in the serial solver.
    // The cell-centre coordinate must use the GLOBAL index (start + i - 1).
    // Initial h = 1 + 0.2*exp(-(x-5)^2), q = 0.
    for (int i = 1; i <= local_n; ++i) {
        // ...
    }

    const double initial_mass = total_mass(U, local_n, dx);

    for (int step = 0; step < steps; ++step) {
        // TODO 5: Update ghost cells at the beginning of every time step.
        // Call exchange_ghosts with the appropriate arguments.

        // Numerical stability checks (provided).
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

        // TODO 6: Compute numerical fluxes for ALL local faces,
        // including both interfaces with ghost cells.
        // Adapt the serial loop to local_n.

        // TODO 7: Advance only physical cells using the finite-volume
        // update from the serial reference, then swap the buffers.

    }

    const double final_mass = total_mass(U, local_n, dx);
    if (rank == 0) {
        cout << setprecision(16)
             << "Finished at t = " << steps * dt << '\n'
             << "Initial mass = " << initial_mass << '\n'
             << "Final mass = " << final_mass << '\n'
             << "Mass change = " << final_mass - initial_mass << '\n';
    }

    // Each rank writes its own CSV. This avoids concurrent writes.
    ofstream out("shallow_water_mpi_rank_" + to_string(rank) + ".csv");
    if (!out) {
        cerr << "Cannot open output file at rank " << rank << '\n';
        MPI_Abort(MPI_COMM_WORLD, 1);
    }
    out << setprecision(16) << "x,h,u\n";
    for (int i = 1; i <= local_n; ++i) {
        // TODO 8: Output the global cell-centre coordinate, h, and u=q/h.
    }

    MPI_Finalize();
    return 0;
}
