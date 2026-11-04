cmake_minimum_required(VERSION 4.3)
project(menuProjet C)

set(CMAKE_C_STANDARD 11)

add_executable(GestionClients
        main.c
        ../client.c
)

target_include_directories(GestionClients PRIVATE ..)