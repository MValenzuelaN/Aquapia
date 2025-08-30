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
 
#include <stdio.h>
#include <stdlib.h>

struct MatrixRio { //Pais
	unsigned int vertex; //N Total de Ciudades en el pais
    int* adyacen; //Arreglo con los Rios
};
/*
 *
 */
struct ListaRios { //Lista de Paises
	struct MatrixRio Rios; //Informacion del Pais
	struct MatrixRio Consultas; //Informacion de las consultas
	struct ListaRios *next; //Puntero al siguiente Pais
};
