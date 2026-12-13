#include "ising2d.h"
#include <filesystem>
#include <iomanip>
#include <sstream>

std::string formatTemperature(double T) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << T;
    return oss.str();
}

int main(int argc, char* argv[]) 
{
    namespace fs = std::filesystem;

    fs::path out_dir = (argc > 1) ? fs::path(argv[1]) : fs::path("output");
    fs::create_directories(out_dir);
    
    std::cout << "Initializing thermalization..." << std::endl;
    std::vector<double> temperatures = {1.50, 2.27, 4.00};
    std::vector<std::pair<int, std::string>> configs = {
        {0, "damas"},
        {1, "ordenado"},
        {2, "aleatorio"}
    };

    for (double T : temperatures) {
        for (const auto& [id, name] : configs) {
            Ising2D lattice(30, 30);
            lattice.initGrid(id);
            std::string filename = (out_dir / ("term_L30_T" + formatTemperature(T) + "_" + name + ".dat")).string();
            std::cout << "Preparing configuration: " << filename << std::endl;
            lattice.thermalize(T, 1500, filename);
        }
    }

    for(int L : {10, 30, 50}) {
        Ising2D lattice(L, L);
        lattice.initGrid(0); // Assuming "damas" configuration
        std::string filename = (out_dir / ("term_L" + std::to_string(L) + "_T" + formatTemperature(2.27) + "_damas.dat")).string();
        std::cout << "Preparing configuration: " << filename << std::endl;
        lattice.thermalize(2.27, 1500, filename);
    }

    std::vector<double> temperaturas;
    for (double T = 0.5; T < 1.99; T += 0.15) temperaturas.push_back(T);
    for (double T = 2.0; T <= 2.601; T += 0.03) temperaturas.push_back(T);
    for (double T = 2.75; T <= 5.001; T += 0.15) temperaturas.push_back(T);

    for (int L : {10, 20, 30, 40, 50}) {
        std::cout << "Simulando red " << L << "x" << L << "...\n";
        Ising2D lattice(L, L);
        std::ofstream out_E(out_dir / ("Energia_L" + std::to_string(L) + ".dat"));
        std::ofstream out_M(out_dir / ("Magneti_L" + std::to_string(L) + ".dat"));

        out_E << "# T  <e>  <e^2>  Cv\n";
        out_M << "# T  <|m|>  <m^2>  Chi\n";

        int mcs_equil = 1500;
        int mcs_prod  = 6000;

        for (double T : temperaturas) {
            lattice.initGrid(T < 2.27 ? 1 : 2);
            lattice.simulateTemperature(T, mcs_equil, mcs_prod, out_E, out_M);
        }
    }
    std::cout << "Simulaciones completadas en: " << out_dir << "\n";
    return 0;
}