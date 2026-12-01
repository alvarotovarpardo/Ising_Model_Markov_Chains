#include "ising2d.h"

Ising2D::Ising2D(int rows, int cols)
{
    Lx = rows;
    Ly = cols;
    N = rows*cols;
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
                s[idx] = ((i + j) % 2 == 0) ? 1 : -1;
            } else if (type == 1) {
                s[idx] = 1;
            } else {
                // random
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