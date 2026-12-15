# Simulación Monte Carlo del modelo de Ising 2D

Código en C++17 (algoritmo de Metropolis) y script en Python 3 para las gráficas.

## Archivos

- `main.cpp`, `ising2d.cpp`, `ising2d.h`: simulación en C++.
- `ising_plots.py`: generación de gráficas (requiere `numpy` y `matplotlib`).
- `CMakeLists.txt`: compilación opcional con CMake.

## Opción A: con CMake

Desde el directorio raíz:

    cmake -S . -B build
    cmake --build build --config Release

Esto compila y lanza la simulación en C++ y, a continuación, genera los gráficos en Python.
Si se prefiere ejecutar solo una de las dos partes:

- Solo la simulación C++:

      cmake --build build --target run_simulation --config Release

- Solo el script de gráficas:

      cmake --build build --target run_plots --config Release

CMake crea la carpeta `build` por sí mismo, no hace falta crearla antes.

## Opción B: sin CMake

Los tres ficheros de C++ y el script de Python deben estar en el mismo directorio.

**1. Compilar**

- Windows con Visual Studio: abrir el *x64 Native Tools Command Prompt for VS* (un
  `cmd` normal no tiene `cl` en el `PATH`) y ejecutar:

      cl /EHsc /O2 /std:c++17 /W4 /utf-8 main.cpp ising2d.cpp /Fe:ising.exe

- Windows con MinGW, Linux o macOS:

      g++ -std=c++17 -O3 -Wall -Wextra main.cpp ising2d.cpp -o ising

Es importante mantener la optimización (`/O2` o `-O3`): sin ella la simulación es
varias veces más lenta.

**2. Ejecutar la simulación** (genera los ficheros de datos en el directorio actual):

    ising.exe        (Windows)
    ./ising          (Linux / macOS / MinGW)

**3. Generar las gráficas** (desde el mismo directorio):

    pip install numpy matplotlib
    python ising_plots.py

## Notas

- Ejecutar siempre desde el directorio donde están los archivos, para que el script de
  Python encuentre los datos que escribe el ejecutable.
- Si se usa `CMake` con el generador de Visual Studio, hay que indicar `--config Release`;
  sin él se compila en Debug y la simulación es mucho más lenta.