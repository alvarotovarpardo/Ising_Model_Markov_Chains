cmake_minimum_required(VERSION 3.16)
project(Ising2D_MonteCarlo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Tipo de compilacion" FORCE)
endif()

if(MSVC)
    add_compile_options(/O2 /W4)
else()
    add_compile_options(-O3 -Wall -Wextra)
endif()

# Usar .venv local si existe. Si no, buscar Python3 del sistema
set(VENV_PYTHON_UNIX "${CMAKE_SOURCE_DIR}/.venv/bin/python")
set(VENV_PYTHON_WIN  "${CMAKE_SOURCE_DIR}/.venv/Scripts/python.exe")

if(EXISTS "${VENV_PYTHON_UNIX}")
    set(PYTHON_EXEC "${VENV_PYTHON_UNIX}")
elseif(EXISTS "${VENV_PYTHON_WIN}")
    set(PYTHON_EXEC "${VENV_PYTHON_WIN}")
else()
    find_package(Python3 COMPONENTS Interpreter REQUIRED)
    set(PYTHON_EXEC "${Python3_EXECUTABLE}")
endif()

add_executable(ising2d
    main.cpp
    ising2d.cpp
)
target_include_directories(ising2d PRIVATE "${CMAKE_SOURCE_DIR}")

set(DATA_DIR "${CMAKE_SOURCE_DIR}/output")
set(FIG_DIR "${DATA_DIR}/figuras")
set(PLOT_SCRIPT "${CMAKE_SOURCE_DIR}/ising_plots.py")

# Target 1: C++ simulation
add_custom_target(run_simulation
    COMMAND ${CMAKE_COMMAND} -E make_directory "${DATA_DIR}"
    COMMAND $<TARGET_FILE:ising2d> "${DATA_DIR}"
    DEPENDS ising2d
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    COMMENT "[1/2] Ejecutando simulacion Monte Carlo en C++..."
    VERBATIM
)

# Target 2: Plot simulation
add_custom_target(run_plots
    COMMAND ${CMAKE_COMMAND} -E make_directory "${FIG_DIR}"
    COMMAND "${PYTHON_EXEC}" "${PLOT_SCRIPT}" --input-dir "${DATA_DIR}" --output-dir "${FIG_DIR}"
    DEPENDS run_simulation "${PLOT_SCRIPT}"
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    COMMENT "[2/2] Generating graphs..."
    VERBATIM
)

# Target default: simulation + plots
add_custom_target(generar_todo ALL
    DEPENDS run_plots
    COMMENT "Complete pipeline finalized."
)