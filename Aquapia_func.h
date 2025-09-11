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
#ifndef AQUAPIA_FUNC_H
#define AQUAPIA_FUNC_H

#include <stdio.h>
#include <stdlib.h>
#include "Aquapia_struct.h"

static struct MatrixRio *crearRioVacio(unsigned int v) {
	struct MatrixRio *Rios = (struct MatrixRio *)calloc(1, sizeof(struct MatrixRio));
	if (!Rios) {
		fprintf(stderr, "Error: sin memoria para MatrixRio.\n");
		exit(EXIT_FAILURE);
	}
	Rios->vertex = v;
	Rios->adyacen = (int *)calloc(Rios->vertex, sizeof(int));
	if (!Rios->adyacen) {
		fprintf(stderr, "Error: sin memoria para adyacen.\n");
		free(Rios);
		exit(EXIT_FAILURE);
	}
	return Rios;
}
/*
 *
 */
static struct MatrixRio *InsertarRaices(struct MatrixRio *G, struct MatrixRio *F) {
	for (unsigned int i = 0; i < F->vertex; i++) {
		int c = F->adyacen[i];
		if (c >= 1 && (unsigned int)c <= G->vertex) {
			G->adyacen[c - 1] = -1;
		}
	}
	return G;
}
/*
 *
 */
static struct MatrixRio *InsertarHojas(struct MatrixRio *G, struct MatrixRio *XY, int x) {
	unsigned int s, b = 0, t = 0, *u = NULL, v = 0, w = 0, sum = 0;
	int r, f;
	s = XY->vertex / 2;
	for (unsigned int i = 0; i < G->vertex; i++) {
		if (G->adyacen[i] == x) v++;
	}
	u = (unsigned int *)calloc(v, sizeof(unsigned int));
	if (!u) return G;
	for (unsigned int i = 0; i < G->vertex; i++) {
	for (unsigned int j = 0; j < XY->vertex; j++) {
		if (G->adyacen[i] == x && XY->adyacen[j] == (int)(i + 1)) {
			if (j < s) {
				r = XY->adyacen[j + s];
				if (r >= 1 && (unsigned int)r <= G->vertex && G->adyacen[r - 1] == 0) {
					G->adyacen[r - 1] = (int)(i + 1);
					for (unsigned int z = 0; z < v; z++) {
						for (unsigned int a = 0; a < XY->vertex; a++) {
							if (u[z] == i + 1 || XY->adyacen[a] == r) { b++; t = 1; }
						}
					}
					if (t == 0 && b > 1) { u[w++] = (unsigned int)(i + 1); }
					t = 0; b = 0;
				}
			} else {
				f = XY->adyacen[j - s];
				if (f >= 1 && (unsigned int)f <= G->vertex && G->adyacen[f - 1] == 0) {
					G->adyacen[f - 1] = (int)(i + 1);
					for (unsigned int z = 0; z < v; z++) {
						for (unsigned int a = 0; a < XY->vertex; a++) {
							if (u[z] == i + 1 || XY->adyacen[a] == f) { b++; t = 1; }
						}
					}
					if (t == 0 && b > 1) { u[w++] = (unsigned int)(i + 1); }
					t = 0; b = 0;
				}
			}
		}
	}
}
	for (unsigned int i = 0; i < G->vertex; i++) if (G->adyacen[i] != 0) sum++;
	if (sum != 0) {
		for (unsigned int h = 0; h < v; h++) if (u[h] != 0) InsertarHojas(G, XY, (int)u[h]);
	}
	free(u);
	return G;
}
/*
 *
 */
static struct ListaRios *CrearListaVacia(struct ListaRios *q) { return NULL; }
/*
 *
 */
static struct ListaRios *InsertDAtBeg(struct MatrixRio *G, struct MatrixRio *AB, struct ListaRios *p) {
	struct ListaRios *q = (struct ListaRios *)calloc(1, sizeof(struct ListaRios));
	if (!q) return p;
	q->Rios = *G;
	q->Consultas = *AB;
	q->next = p;
	return q;
}
/*
 *
 */
static struct ListaRios *InsertAtEnd(struct MatrixRio *G, struct MatrixRio *AB, struct ListaRios *p) {
	struct ListaRios *q = (struct ListaRios *)calloc(1, sizeof(struct ListaRios));
	if (!q) return p;
	q->Rios = *G;
	q->Consultas = *AB;
	q->next = NULL;
	if (!p) return q;
	struct ListaRios *o = p;
	while (o->next) o = o->next;
	o->next = q;
	return p;
}
/*
 *
 */
static int RaizdeRio(struct MatrixRio *G, int x) {
	if (!G || x < 1 || (unsigned int)x > G->vertex) return -1;
	int u = x, v = x;
	while (u != -1) {
		v = u;
		int idx = v - 1;
		if ((unsigned int)idx >= G->vertex) return -1;
		u = G->adyacen[idx];
	}
	return v;
}
/*
 *
 */
static unsigned int NaRaiz(struct MatrixRio *G, int x) {
	if (!G || x < 1 || (unsigned int)x > G->vertex) return 0;
	int u = x;
	unsigned int n = 0;
	while (u != -1) {
		int idx = u - 1;
		if ((unsigned int)idx >= G->vertex) break;
		u = G->adyacen[idx];
		n++;
	}
	return n;
}
/*
 *
 */
static void DobloONo(struct MatrixRio *G, int x, int y, unsigned int a, unsigned int b) {
	int *r = NULL, *g = NULL;
	r = (int *)calloc(a ? a : 1, sizeof(int));
	g = (int *)calloc(b ? b : 1, sizeof(int));
	if (!r || !g) {
		free(r);
		free(g);
		puts("0");
		return;
	}
	int u = x, s = y;
	unsigned int v = 0, w = 0;
	while (u != -1) {
		r[v++] = u;
		if ((unsigned int)(u - 1) >= G->vertex) break;
		u = G->adyacen[u - 1];
	}
	while (s != -1) {
		g[w++] = s;
		if ((unsigned int)(s - 1) >= G->vertex) break;
		s = G->adyacen[s - 1];
	}
	if (a >= b) {
		for (unsigned int i = 0; i < b; i++) {
			if (r[a - 1 - i] != g[b - 1 - i]) {
				unsigned int idx = (i == 0) ? (a - 1) : (a - i);
				printf("%d\n", r[idx]);
				free(r);
				free(g);
				return;
			}
		}
	} else {
		for (unsigned int i = 0; i < a; i++) {
			if (r[a - 1 - i] != g[b - 1 - i]) {
				unsigned int idx = (i == 0) ? (b - 1) : (a - i);
				printf("%d\n", g[idx]);
				free(r);
				free(g);
				return;
			}
		}
	}
	puts("0");
	free(r);
	free(g);
}
/*
 *
 */
static void RecorrerListaRios(struct ListaRios *p) {
	if (!p) {
		puts("No hay paises");
		return;
	}
	while (p) {
		struct MatrixRio G = p->Rios;
		unsigned int s = p->Consultas.vertex / 2;
		for (unsigned int i = 0; i < s; i++) {
			int t = RaizdeRio(&G, p->Consultas.adyacen[i]);
			int q = RaizdeRio(&G, p->Consultas.adyacen[i + s]);
			if (t != q) {
				puts("-1");
			} else {
				unsigned int n = NaRaiz(&G, p->Consultas.adyacen[i]);
				unsigned int m = NaRaiz(&G, p->Consultas.adyacen[i + s]);
				DobloONo(&G, p->Consultas.adyacen[i], p->Consultas.adyacen[i + s], n, m);
			}
		}
		puts("");
		p = p->next;
	}
}

#endif /* AQUAPIA_FUNC_H */


