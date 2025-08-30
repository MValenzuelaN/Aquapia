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
#include "Aquapia_func.h"

int main() {
    unsigned int C, R, S, Q;

    // Leer la primera linea. El bucle se detiene cuando C, R, S y Q son 0[cite: 88].
    while (scanf("%d %d %d %d", &C, &R, &S, &Q) == 4 && (C != 0 || R != 0 || S != 0 || Q != 0)) {

        // Validar restricciones del problema [cite: 84]
        if (C >= 2 && R > 0 && S > 0 && Q > 0 && R <= C / 2 && S <= C - 1) {
            
            // --- 1. LECTURA DE DATOS PARA EL CASO DE PRUEBA ACTUAL ---
            
            // 'G' representara el sistema de rios, donde adyacen[i] es el padre de la ciudad i+1.
            struct MatrixRio *G = crearRioVacio(C);
            
            // 'F' almacenara las R ciudades que son fuentes de rio.
            struct MatrixRio *F = crearRioVacio(R);
            for (unsigned int i = 0; i < R; i++) {
                scanf("%d", &F->adyacen[i]);
            }

            // 'XY' almacenara los S tramos de rio (origen X, destino Y).
            struct MatrixRio *XY = crearRioVacio(2 * S);
            for (unsigned int j = 0; j < S; j++) {
                scanf("%d %d", &XY->adyacen[j], &XY->adyacen[S + j]);
            }

            // 'AB' almacenara las Q consultas (ciudad A, ciudad B).
            struct MatrixRio *AB = crearRioVacio(2 * Q);
            for (unsigned int z = 0; z < Q; z++) {
                scanf("%d %d", &AB->adyacen[z], &AB->adyacen[Q + z]);
            }

            // --- 2. CONSTRUCCION DEL ARBOL ---

            // Marcar las ciudades raiz. Una raiz no tiene padre, se marca con -1.
            for (unsigned int i = 0; i < R; i++) {
                G->adyacen[F->adyacen[i] - 1] = -1;
            }

            // Establecer la relacion padre-hijo para cada tramo de rio.
            // Si el agua fluye de X a Y, entonces X es el padre de Y.
            for (unsigned int j = 0; j < S; j++) {
                int padre = XY->adyacen[j];
                int hijo = XY->adyacen[S + j];
                G->adyacen[hijo - 1] = padre;
            }

            // --- 3. PROCESAMIENTO DE CONSULTAS Y SALIDA ---

            // La salida de cada caso de prueba debe empezar con una linea en blanco[cite: 91, 92].
            printf("\n");

            for (unsigned int i = 0; i < Q; i++) {
                int ciudadA = AB->adyacen[i];
                int ciudadB = AB->adyacen[i + Q];

                // Encontrar la raiz de cada ciudad para ver si estan en el mismo rio.
                int raizA = RaizdeRio(G, ciudadA);
                int raizB = RaizdeRio(G, ciudadB);

                if (raizA != raizB) {
                    // Si las raices son diferentes, es imposible viajar entre ellas[cite: 93].
                    printf("-1\n");
                } else {
                    // Si estan en el mismo rio, determinar si se necesita cambio de corriente.
                    unsigned int distA = NaRaiz(G, ciudadA);
                    unsigned int distB = NaRaiz(G, ciudadB);
                    DobloONo(G, ciudadA, ciudadB, distA, distB);
                }
            }
            
            // --- 4. LIBERAR MEMORIA ---
            free(G->adyacen);
            free(G);
            free(F->adyacen);
            free(F);
            free(XY->adyacen);
            free(XY);
            free(AB->adyacen);
            free(AB);
        }
    }

    return 0;
}
