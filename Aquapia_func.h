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
#include "Aquapia_struct.h"

struct MatrixRio* crearRioVacio (unsigned int v) { // v = N de ciudades del pais
	struct MatrixRio* Rios;

	Rios = calloc (1,sizeof(struct MatrixRio));
	Rios->vertex = v;
	Rios->adyacen = calloc (Rios->vertex,sizeof(int));
	return Rios;
}
/*
 *
 */
struct MatrixRio* InsertarRaices (struct MatrixRio *G, struct MatrixRio *F) {

	for (unsigned int i = 0; i < F->vertex; i++) {
		G->adyacen[F->adyacen[i]-1] = -1;
	}
	return G;
}
/*
 *
 */
struct MatrixRio* InsertarHojas (struct MatrixRio* G, struct MatrixRio* XY, int x) {
	unsigned int s, b=0, t=0, *u, v=0, w=0, sum=0;
	int r, f;
	u = NULL;
	s = XY->vertex/2;

	for (unsigned int i = 0; i < G->vertex; i++) {
	    if (G->adyacen[i] == x) {
	    	v = v+1;
	    }
	}
	u = calloc (v,sizeof(unsigned int));

	for (unsigned int q = 0; q < v; q++) {
		u[q]= 0;
	}
	for (unsigned int i = 0; i < G->vertex; i++) {
		for (unsigned int j = 0; j < XY->vertex; j++) {
			if (G->adyacen[i] == x && XY->adyacen[j] == i+1) {
				if (j < s) {
				    r = XY->adyacen[j+s];
					if (G->adyacen[r-1] == 0) {
						G->adyacen[r-1] = i+1;

		                for (unsigned int z = 0; z < v; z++) {
					        for (unsigned int a = 0; a < XY->vertex; a++) {
						        if (u[z] == i+1 || XY->adyacen[a] == r) {
							        b = b+1;
                                    t = 1;					
				                }
					        }
				        }
				        if (t == 0 && b > 1) {
					        u[w] = i+1;
					        w = w+1;
				        }
			            t = 0;
			            b = 0;
					}
				}
				if (j >= s) {
				    f = XY->adyacen[j-s];
				    if (G->adyacen[f-1] == 0) {
				    	G->adyacen[f-1] = i+1;

			            for (unsigned int z = 0; z < v; z++) {
					        for (unsigned int a = 0; a < XY->vertex; a++) {
						        if (u[z] == i+1 || XY->adyacen[a] == f) {
							        b = b+1;
                                    t = 1;					
				                }
					        }
				        }
				        if (t == 0 && b > 1) {
					        u[w] = i+1;
					        w = w+1;
				        }
			            t = 0;
			            b = 0;
				    }   
				}
			}
	    }
	}
	for (unsigned int i = 0; i < G->vertex; i++) {
		if (G->adyacen[i] != 0) {
			sum = sum + 1;
		}
	}
	if (sum != 0) {
		for (unsigned int h = 0; h < v; h++) {
	        if (u[h] != 0) {
	        	InsertarHojas (G, XY, u[h]);
	        }
	    }
	}
	return G;
}
/*
 *
 */
struct ListaRios* CrearListaVacia (struct ListaRios *q) {

	q = NULL;
    return q;
}
/*
 *
 */
struct ListaRios* InsertDAtBeg (struct MatrixRio* G, struct MatrixRio* AB, struct ListaRios* p) {
    struct ListaRios *q;

    q = calloc (1,sizeof(struct ListaRios));
    q->Rios = *G;
    q->Consultas = *AB;
    q->next = p;
    return q;
}
/*
 *
 */
struct ListaRios *InsertAtEnd (struct MatrixRio* G, struct MatrixRio* AB, struct ListaRios* p) {
    struct ListaRios *q, *o;
   
    q = calloc (1,sizeof(struct ListaRios));
    q->Rios = *G;
    q->Consultas = *AB;
    q->next = NULL;
    o = p;
    while (o->next != NULL) {
    	o = o->next;
    }
    o->next = q;
    return p;
}
/*
 *
 */
int RaizdeRio (struct MatrixRio *G, int x) {
	int u, v;

	u = x;
	while (u != -1) {
		v = u;
		u = G->adyacen[v-1];
	}
	return v;
}
/*
 *
 */
unsigned int NaRaiz (struct MatrixRio *G, int x) {
	int u, v;
	unsigned int n=0;
	u = x;
	
	while (u != -1) {
		v = u;
		u = G->adyacen[v-1];
		n = n + 1;
	}
	return n;
}
/*
 *
 */
void DobloONo (struct MatrixRio* G, int x, int y, unsigned int a, unsigned int b) {
	int *r, *g, u, s, v=0, w=0;
    r = NULL;
    g = NULL;
    r = calloc(a,sizeof(int));
    g = calloc(b,sizeof(int));
    u = x;
    s = y;

    while (u != -1) {
		r[v] = u;
		u = G->adyacen[u-1];
		v = v+1;
	}
	while (s != -1) {
		g[w] = s;
		s = G->adyacen[s-1];
		w = w+1;
	}
    if (a >= b) {
    	for (unsigned int i = 0; i < b; i++) {
    	    if (r[a-1-i] != g[b-1-i]) {
    		    printf ("%d\n", r[a-i]);
    		    return;
    	    }
        }
    }
    if (b > a) {
    	for (unsigned int i = 0; i < a; i++) {
    	    if(r[a-1-i] != g[b-1-i]){
    		    printf ("%d\n", g[a-i]);
    		    return;
    	    }
        }
    }
    printf ("0\n");
}
/*
 *
 */
void RecorrerListaRios (struct ListaRios *p) {
    unsigned int s, n, m;
    int t, q;
    struct MatrixRio *G;

    if (p == NULL) {
        printf ("No hay paises");
        return;
    }
    while (p != NULL) {
        //Aqui empieza el output
        *G = p->Rios;
        s = p->Consultas.vertex/2;
        for (unsigned int i = 0; i < s; i++) {
        	t = RaizdeRio (G, p->Consultas.adyacen[i]);
        	q = RaizdeRio (G, p->Consultas.adyacen[i+s]);

        	if (t != q) {
        		printf ("-1\n");
        	}
        	if (t == q) {
        		n = NaRaiz (G, p->Consultas.adyacen[i]);
                m = NaRaiz (G, p->Consultas.adyacen[i+s]);
                DobloONo (G, p->Consultas.adyacen[i], p->Consultas.adyacen[i+s], n, m);
        	}
        }
        printf ("\n");
        //Aqui termina el output
        p = p->next;
    }
}

