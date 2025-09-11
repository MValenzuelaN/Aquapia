/******************************************************************
 *
 * Trabajo2: El problema de Acquapia. 
 *
 * Programmers: Fernanda Huaiquimilla Quilapi
 *              Matias Valenzuela Nuche
 *
 * Santiago de Chile, 18-06-2022
 *
 ******************************************************************/
 
#ifndef AQUAPIA_STRUCT_H
#define AQUAPIA_STRUCT_H


#include <stdio.h>
#include <stdlib.h>


struct MatrixRio { // País
unsigned int vertex; // N total de ciudades
int *adyacen; // adyacen[i] = padre de ciudad (i+1) o -1 si raíz
};


struct ListaRios { // Lista de países
struct MatrixRio Rios; // Info del país
struct MatrixRio Consultas; // AB por país
struct ListaRios *next; // Sig.
};


#endif /* AQUAPIA_STRUCT_H */
