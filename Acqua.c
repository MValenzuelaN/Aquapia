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

int main(void) {
unsigned int C, R, S, Q;
int first = 1;


// Lee casos hasta EOF o 0 0 0 0
while (scanf("%u %u %u %u", &C, &R, &S, &Q) == 4 && (C || R || S || Q)) {
    if (C >= 2 && R > 0 && S > 0 && Q > 0 && R <= C / 2 && S <= C - 1) {
        struct MatrixRio *G = crearRioVacio(C);
        struct MatrixRio *F = crearRioVacio(R);
        for (unsigned int i = 0; i < R; i++) {
            if (scanf("%d", &F->adyacen[i]) != 1) return 0;
        }
        struct MatrixRio *XY = crearRioVacio(2 * S);
        for (unsigned int j = 0; j < S; j++) {
            if (scanf("%d %d", &XY->adyacen[j], &XY->adyacen[S + j]) != 2) return 0;
        }
        struct MatrixRio *AB = crearRioVacio(2 * Q);
        for (unsigned int z = 0; z < Q; z++) {
            if (scanf("%d %d", &AB->adyacen[z], &AB->adyacen[Q + z]) != 2) return 0;
        }

        // Raices
        for (unsigned int i = 0; i < R; i++) {
            int c = F->adyacen[i];
            if (c >= 1 && c <= (int)C) G->adyacen[c - 1] = -1;
        }
        
        // Aristas X->Y (padre->hijo)
        for (unsigned int j = 0; j < S; j++) {
            int padre = XY->adyacen[j];
            int hijo = XY->adyacen[S + j];
            if (hijo >= 1 && hijo <= (int)C) G->adyacen[hijo - 1] = padre;
        }
        
        if (!first) puts("");
        first = 0;
        
        for (unsigned int i = 0; i < Q; i++) {
            int A = AB->adyacen[i];
            int B = AB->adyacen[i + Q];
            int raizA = RaizdeRio(G, A);
            int raizB = RaizdeRio(G, B);
            if (raizA != raizB) {
                puts("-1");
            } else {
                unsigned int da = NaRaiz(G, A);
                unsigned int db = NaRaiz(G, B);
                DobloONo(G, A, B, da, db);
            }
        }
        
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

