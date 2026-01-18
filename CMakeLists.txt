cmake_minimum_required(VERSION 3.10)
project(HighwayTutorSystem)

#specifica di compilazione ottimizzata
add_compile_options(-O2)

# Imposta lo standard C++ (C++17 consigliato, ma C++11 è il minimo per smart pointers/lambda)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Specifica dove trovare i file header (.h)
include_directories(include)

# --- Eseguibile 1: Simulator ---
add_executable(Simulator 
    src/Simulator_main.cpp 
    src/Simulator.cpp 
    src/Highway.cpp
)

# --- Eseguibile 2: Tutor ---
add_executable(Tutor 
    src/Tutor_main.cpp 
    src/Tutor.cpp 
    src/Highway.cpp
)

# --- Gestione Cartella Data ---
# Copia la cartella Data nella directory di build.
# Questo è fondamentale perché il codice C++ cerca "Data/Highway.txt".
file(COPY Data DESTINATION ${CMAKE_BINARY_DIR})