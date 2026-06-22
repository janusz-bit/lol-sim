cmake_minimum_required(VERSION 3.18)
project(lol_sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Pybind11 — pobrane via FetchContent jeśli nie znaleziono systemowo
find_package(pybind11 CONFIG QUIET)
if(NOT pybind11_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        pybind11
        GIT_REPOSITORY https://github.com/pybind/pybind11.git
        GIT_TAG v2.13.6
    )
    FetchContent_MakeAvailable(pybind11)
endif()

# Biblioteka nagłówkowa + bindings
pybind11_add_module(lol_sim_core SHARED
    src/Champion.cpp
    src/Item.cpp
    src/Rune.cpp
    src/CombatSimulator.cpp
    src/bindings.cpp
)

target_include_directories(lol_sim_core PRIVATE include)
target_compile_features(lol_sim_core PRIVATE cxx_std_17)