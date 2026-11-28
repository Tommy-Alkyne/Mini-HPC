#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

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

void update_ghost(vector<State>& U, int N) {
    U[0] = U[N];
    U[N + 1] = U[1];
}

int main(int argc, char *argv[]) {
    const int N = 200;
    const double length = 10.0;
    const double dx = length / N;
    const double dt = 0.005;
    const int steps = 200;

    // Physical cells: 1 ... N; ghost cells: 0 and N+1.
    vector<State> U(N + 2), U_new(N + 2);
    // F[i] is the numerical flux between cells i and i+1.
    vector<State> F(N + 1);

    for (int i = 1; i <= N; i++) {
        double x = (i - 0.5) * dx;
        U[i] = {1.0 + 0.2 * exp(-pow(x - 5.0, 2)), 0.0};
    }

    for (int step = 0; step < steps; step++) {
        update_ghost(U, N);

        // Fixed time step for this case; guard against unsafe changes.
        double amax = 0.0;
        for (int i = 1; i <= N; i++) {
            if (!(U[i].h > 0.0) || !isfinite(U[i].h) || !isfinite(U[i].q)) {
                cerr << "Invalid state at step " << step << '\n';
                return 1;
            }
            amax = max(amax, wave_speed(U[i]));
        }
        if (amax * dt / dx > 0.9) {
            cerr << "CFL too large at step " << step << '\n';
            return 1;
        }

        for (int i = 0; i <= N; i++) {
            F[i] = numerical_flux(U[i], U[i + 1]);
        }
        for (int i = 1; i <= N; i++) {
            U_new[i].h = U[i].h - dt / dx * (F[i].h - F[i - 1].h);
            U_new[i].q = U[i].q - dt / dx * (F[i].q - F[i - 1].q);
        }
        U.swap(U_new);
    }

    ofstream out("shallow_water.csv");
    if (!out) {
        cerr << "Cannot open output file\n";
        return 1;
    }
    out << setprecision(16) << "x,h,u\n";
    for (int i = 1; i <= N; i++) {
        double x = (i - 0.5) * dx;
        out << x << ',' << U[i].h << ',' << U[i].q / U[i].h << '\n';
    }
    cout << "Finished at t = " << steps * dt << '\n';
    return 0;
}
