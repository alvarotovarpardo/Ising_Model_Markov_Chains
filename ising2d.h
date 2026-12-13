#pragma once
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
    std::mt19937 rand;
    std::uniform_real_distribution<double> dist_uni;
    std::uniform_int_distribution<int> dist_idx;
    void buildNeighbors();
    void stepMCS(double& E, int& M, const double prob[5]);

public:
    Ising2D(int rows, int cols);

    void initGrid(int type);
    double totalEnergy() const;
    double totalMagn() const;
    void thermalize(double T, int MCS, const std::string& outPath);
    void simulateTemperature(double T, int MCS_eq, int MCS_meas, std::ofstream& outE, std::ofstream& outM);
};