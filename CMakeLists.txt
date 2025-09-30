cmake_minimum_required(VERSION 3.20) # Versão mínima do CMake
project(banco VERSION 1.0 LANGUAGES CXX) # Nome e versão do projeto
# Definir padrão c++ moderno
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Definir fontes
add_executable(prog
    src/main.cpp
    src/banco.cpp
)
# Incluir diretórios de headers
target_include_directories(prog PRIVATE include)