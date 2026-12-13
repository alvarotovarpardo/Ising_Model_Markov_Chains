#include "ising2d.h"

Ising2D::Ising2D(int rows, int cols)
{
    Lx = rows;
    Ly = cols;
    N = rows*cols;
    s.resize(N,1);
    buildNeighbors();
    J = 1.0; 
    kB = 1.0; 
}

void Ising2D::buildNeighbors()
{
    up.resize(N); down.resize(N);
    left.resize(N); right.resize(N);

    for(int i = 0; i < Lx; i++){
        for(int j = 0; j < Ly; j++){
            int idx = i * Ly + j;
            up[idx]    = ((i - 1 + Lx) % Lx) * Ly + j;
            down[idx]  = ((i + 1) % Lx) * Ly + j;
            left[idx]  = i * Ly + ((j - 1 + Ly) % Ly);
            right[idx] = i * Ly + ((j + 1) % Ly);
        }
    }
}

void Ising2D::initGrid(int type)
{
    for (int i = 0; i < Lx; ++i) {
        for (int j = 0; j < Ly; ++j) {
            int idx = i * Ly + j;
            if (type == 0) {
                s[idx] = ((i + j) % 2 == 0) ? 1 : -1; // Tablero de damas
            } else if (type == 1) {
                s[idx] = 1; // Ordenado
            } else {
                dist_uni(rand) < 0.5 ? 1 : -1; // Aleatorio
            }
        }
    }
}

double Ising2D::totalEnergy() const 
{
    double E = 0.0;
    for(int i = 0; i < N; i++){
        E += -J * s[i] * (s[left[i]] + s[down[i]]);
    }
    return E;
}

double Ising2D::totalMagn() const
{
    int M = 0;
    for(int i : s) M += i;
    return M;
}

void Ising2D::thermalize(double T, int MCS, const std::string& outPath)
{
    double beta = 1.0 / (kB * T);
    // 2. Calculate \Delta E for spin flips:
    //    \Delta E = 2J * s_i * sum_{neighbors} s_j. As s_i = ±1, this simplifies the calculation.
    //    and \Delta E = -4, -2, 0, +2, +4

    // double prob[5];
    // for(int dE = -4; dE <= 4; dE += 2){
    //     prob[(dE+4)/2] = std::exp(-beta * dE);
    // }
    double prob[5] = {1.0, 1.0, std::exp(-4.0 * beta * J), 1.0, std::exp(-8.0 * beta * J)};
    double E = totalEnergy();
    int M = totalMagn();

    // 3. Register temperature
    std::ofstream out(outPath);
        out << "# MCS  e(t)  m(t)  |m(t)|";
        out << 0 << " " << (E / N) << " " << (static_cast<double>(M) / N)
            << " " << (std::abs(static_cast<double>(M)) / N) << "\n";

    // 4. MonteCarlo Step: N random tries. 1 external loop MCS, one internal for N.
    // In each try, select a random spin dist_idx(rand), sum over its neighbors, calculate s[idx] * sum_neighbors, and determine \Delta E.
    for (int mcs = 1; mcs <= MCS; ++mcs) {
        for (int n = 0; n < N; ++n) {
            int idx = dist_idx(rand);
            int sum_neighbors = s[up[idx]] + s[down[idx]] + s[left[idx]] + s[right[idx]];
            // 4. Use Metropolis algorithm to decide whether to flip each spin:
            //    If \Delta E <= 0, flip the spin. Otherwise, flip with probability exp(-\Delta E / (kB * T)).
            int dE = 2 * J * s[idx] * sum_neighbors;
            if (dE <= 0 || dist_uni(rand) < std::exp(-beta * dE)) {
                // s[idx] = -s[idx]; // Before or after???
                E += dE;
                M += 2 * s[idx];
                s[idx] = -s[idx];
            }
        }
        out << mcs << " " << (E / N) << " " << (static_cast<double>(M) / N)
            << " " << (std::abs(static_cast<double>(M)) / N) << "\n";
    }
}

void Ising2D::simulateTemperature(double T, int MCS_eq, int MCS_meas, const std::string& outPathEnergy, const std::string& outPathMagn)
{
    // Measure energy and magnetization for MCS_meas steps
    double beta = 1.0 / (kB * T);
    double E = totalEnergy();
    int M = totalMagn();

    std::ofstream outE(outPathEnergy);
    std::ofstream outM(outPathMagn);
    // TODO - refactor this using thermalize function once it's correctly implemented
    for (int mcs = 1; mcs <= MCS_meas; ++mcs) {
        for (int n = 0; n < N; ++n) {
            int idx = dist_idx(rand);
            int sum_neighbors = s[up[idx]] + s[down[idx]] + s[left[idx]] + s[right[idx]];
            int dE = 2 * J * s[idx] * sum_neighbors;
            if (dE <= 0 || dist_uni(rand) < std::exp(-beta * dE)) {
                E += dE;
                M += 2 * s[idx];
                s[idx] = -s[idx];
            }
        }
    }
    double sum_e = 0.0;
    double sum_e2 = 0.0;
    double sum_m = 0.0;
    double sum_m2 = 0.0;

    for (int mcs = 1; mcs <= MCS_meas; ++mcs) {
        for (int n = 0; n < N; ++n) {
            int idx = dist_idx(rand);
            int sum_neighbors = s[up[idx]] + s[down[idx]] + s[left[idx]] + s[right[idx]];
            int dE = 2 * J * s[idx] * sum_neighbors;
            if (dE <= 0 || dist_uni(rand) < std::exp(-beta * dE)) {
                E += dE;
                M += 2 * s[idx];
                s[idx] = -s[idx];
            }
        }

        double e_esp = E / N;
        double m_esp = std::abs(static_cast<double>(M)) / N;

        sum_e  += e_esp;
        sum_e2 += e_esp * e_esp;
        sum_m  += m_esp;
        sum_m2 += m_esp * m_esp;
    }

    double e_med  = sum_e / MCS_meas;
    double e2_med = sum_e2 / MCS_meas;
    double m_med  = sum_m / MCS_meas;
    double m2_med = sum_m2 / MCS_meas;

    double cv  = N * beta * beta * (e2_med - e_med * e_med);
    double chi = N * beta * (m2_med - m_med * m_med);

    outE << T << " " << e_med << " " << e2_med << " " << cv << "\n";
    outM << T << " " << m_med << " " << m2_med << " " << chi << "\n";
    
}