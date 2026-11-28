cmake_minimum_required(VERSION 3.20)
project(visita-papal-lista-doble)

set(CMAKE_CXX_STANDARD 20)

add_executable(visita-papal-lista-doble main.cpp
        Bibliotecas/Acto.h
        Bibliotecas/Jornada.h
        Bibliotecas/NodoJornada.h
        Bibliotecas/FuncionesAuxiliares.h
        Bibliotecas/FuncionesAuxiliares.cpp)
