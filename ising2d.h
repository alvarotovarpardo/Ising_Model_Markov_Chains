#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <vector>
#include <random>

class Ising2D 
{
private:
    int Lx, Ly, N;
    double J, kB;
    std::vector<int> s; // Spin
    std::vector<int> up, down, left, right;

    void buildNeighbors();

public:
    Ising2D(int rows, int cols);

    void initGrid(int type);
    double totalEnergy() const;
    double totalMagn() const;
};