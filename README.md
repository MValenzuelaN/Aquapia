# Aquapia

Solución al **problema de tránsito fluvial de Aquapia** del ACM International Collegiate Programming Contest 2007 (ICPC Warmup), implementada en C usando un arreglo de padres en lugar de estructuras de árbol tradicionales.

> **Fuente del problema:** [ICPC 2007 Warmup — Problem Set v5](https://www.ic.unicamp.br/~acmcntst/Welcome_files/warmup2007_v5.pdf)

---

## El Problema

En el país ficticio de Aquapia, las ciudades están conectadas por ríos que forman un **bosque de árboles con raíz**. Dado un conjunto de consultas sobre la relación entre dos ciudades, el programa determina:

- Si dos ciudades pertenecen al mismo sistema fluvial (mismo árbol).
- De ser así, cuál es su **Ancestro Común más Bajo (LCA)** — la primera ciudad compartida en ambos caminos hacia la raíz.

Para cada consulta `(A, B)`:
- Imprime `-1` si las ciudades están en sistemas fluviales distintos.
- Imprime `0` si una ciudad es ancestro directo de la otra.
- Imprime el número de nodo del LCA en cualquier otro caso.

---

## Enfoque

El enfoque estándar para este problema usa estructuras de árbol explícitas. Esta solución las evita deliberadamente, representando el bosque completo como un **arreglo plano de padres**:

```
adyacen[i] = padre de la ciudad (i+1), o -1 si la ciudad (i+1) es raíz
```

El LCA se calcula recorriendo ambos nodos hacia su raíz, registrando sus caminos y encontrando el nodo más profundo que comparten. Sin recorridos de árbol, sin estructuras recursivas — solo arreglos y aritmética de índices.

---

## Estructura del Proyecto

```
Aquapia/
├── Acqua.c             # Punto de entrada — parseo de entrada y despacho de consultas
├── Aquapia_struct.h    # Definición de estructuras de datos
├── Aquapia_func.h      # Toda la lógica central (asignación, LCA, recorrido)
└── LICENSE
```

### Estructuras de Datos (`Aquapia_struct.h`)

| Struct | Propósito |
|---|---|
| `MatrixRio` | Representa un país: total de ciudades + arreglo de padres |
| `ListaRios` | Lista enlazada de países con sus consultas asociadas |

### Funciones Principales (`Aquapia_func.h`)

| Función | Descripción |
|---|---|
| `crearRioVacio(v)` | Reserva un `MatrixRio` con `v` ciudades inicializadas en 0 |
| `InsertarRaices(G, F)` | Marca las ciudades raíz con `-1` en el arreglo de padres |
| `InsertarHojas(G, XY, x)` | Inserta aristas dirigidas (padre → hijo) en el grafo |
| `RaizdeRio(G, x)` | Recorre la cadena de padres para encontrar la raíz de la ciudad `x` |
| `NaRaiz(G, x)` | Retorna la profundidad de la ciudad `x` (pasos hasta la raíz) |
| `DobloONo(G, x, y, da, db)` | Encuentra e imprime el LCA de las ciudades `x` e `y` |

---

## Formato de Entrada

El programa lee desde **entrada estándar** y procesa múltiples casos de prueba hasta EOF o el terminador `0 0 0 0`.

```
C R S Q
r₁ r₂ ... rᴿ          ← R ciudades raíz
x₁ y₁                 ⎤
x₂ y₂                 ⎥ S aristas dirigidas (xᵢ → yᵢ, padre → hijo)
...                    ⎦
a₁ b₁                 ⎤
a₂ b₂                 ⎥ Q consultas
...                    ⎦
```

| Parámetro | Descripción |
|---|---|
| `C` | Total de ciudades (≥ 2) |
| `R` | Número de ciudades raíz (1 ≤ R ≤ C/2) |
| `S` | Número de aristas fluviales (1 ≤ S ≤ C−1) |
| `Q` | Número de consultas |

### Ejemplo

```
7 2 4 3
1 5
1 2
1 3
5 6
5 7
2 3
2 6
1 7
```

**Salida:**
```
1
-1
5
```

---

## Compilación y Ejecución

Los tres archivos deben estar en el mismo directorio. Compilar con cualquier compilador compatible con C99:

```bash
gcc -std=c99 -Wall -o aquapia Acqua.c
```

Ejecutar con entrada desde un archivo:

```bash
./aquapia < entrada.txt
```

O de forma interactiva:

```bash
./aquapia
```

> [!NOTE]
> `Aquapia_func.h` y `Aquapia_struct.h` son incluidos por `Acqua.c` — no es necesario compilarlos por separado.

---

## Autores

**Fernanda Huaiquimilla Quilapi** y **Matías Valenzuela Nuche**  
Santiago de Chile — Junio 2022

---

## Licencia

[MIT](LICENSE)
