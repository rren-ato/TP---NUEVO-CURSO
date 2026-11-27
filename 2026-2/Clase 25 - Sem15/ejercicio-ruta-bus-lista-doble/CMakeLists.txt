cmake_minimum_required(VERSION 3.20)
project(ruta-bus-lista-doble)

set(CMAKE_CXX_STANDARD 20)

add_executable(ruta-bus-lista-doble main.cpp
        Bibliotecas/Hora.h
        Bibliotecas/Ubicacion.h
        Bibliotecas/Horario.h
        Bibliotecas/Paradero.h
        Bibliotecas/NodoDoble.h
        Bibliotecas/Contador.h
        Bibliotecas/Ruta.h
        Bibliotecas/Cambio.h
        Bibliotecas/FuncionesAuxiliares.h
        Bibliotecas/FuncionesAuxiliares.cpp)
