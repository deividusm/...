# Referencia C — Certamen 1 INF20125

> Resumen completo para programación en C. Librerías permitidas: `stdio.h`, `string.h`, `math.h`.
> Contenido: librerías estándar, operadores, punteros, matrices, esqueletos por tipo de ejercicio, funciones reutilizables, ordenamientos, errores comunes.

---

## Tabla de contenidos

1. [Plantilla base y compilación](#1-plantilla-base-y-compilación)
2. [Entrada y salida — stdio.h](#2-entrada-y-salida--stdioh)
3. [string.h — manejo de cadenas](#3-stringh--manejo-de-cadenas)
4. [Clasificar caracteres sin ctype.h](#4-clasificar-caracteres-sin-ctypeh)
5. [math.h — funciones matemáticas](#5-mathh--funciones-matemáticas)
6. [Operadores esenciales](#6-operadores-esenciales)
7. [Punteros](#7-punteros)
8. [Matrices estáticas](#8-matrices-estáticas)
9. [Recorridos de matriz](#9-recorridos-de-matriz)
10. [Grillas de caracteres](#10-grillas-de-caracteres)
11. [Filtros sobre vectores](#11-filtros-sobre-vectores)
12. [Procesar cadenas char por char](#12-procesar-cadenas-char-por-char)
13. [Matriz de adyacencia (grafos)](#13-matriz-de-adyacencia-grafos)
14. [Structs](#14-structs)
15. [Múltiples casos de prueba](#15-múltiples-casos-de-prueba)
16. [Esqueletos por tipo de ejercicio](#16-esqueletos-por-tipo-de-ejercicio)
17. [Funciones reutilizables](#17-funciones-reutilizables)
18. [Algoritmos de ordenamiento](#18-algoritmos-de-ordenamiento)
19. [Algoritmos de búsqueda](#19-algoritmos-de-búsqueda)
20. [ASCII útil](#20-ascii-útil)
21. [Errores comunes — checklist](#21-errores-comunes--checklist)
22. [Matrices dinámicas (apéndice)](#22-matrices-dinámicas-apéndice)

---

## 1. Plantilla base y compilación

Empieza siempre todo programa con esta estructura. Las matrices grandes van **como variables globales**: se inicializan en 0 automáticamente y no consumen el stack.

```c
#include <stdio.h>
#include <string.h>
#include <math.h>

int M[505][505];   // global -> inicia en 0
int N, C;

int main(void) {
    scanf("%d %d", &N, &C);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < C; j++)
            scanf("%d", &M[i][j]);

    // ... lógica del problema ...

    return 0;
}
```

### Compilación

```bash
gcc -Wall -O2 -std=c99 prog.c -o prog -lm
./prog < entrada.txt              # redirigir stdin
./prog < entrada.txt > salida.txt  # y stdout
```

> **Importante:** el flag `-lm` es obligatorio si usas `math.h`. Sin él, el enlazador da error.

### Tamaños recomendados

| Restricción del problema | Declaración recomendada |
|---|---|
| `N ≤ 500` | `int M[505][505]` |
| `N ≤ 100` | `int M[105][105]` |
| `N ≤ 10^5` | `int v[100005]` |
| Cadena ≤ 100 | `char s[105]` |

> **Tip:** declara siempre un poquito más grande que el límite para evitar errores off-by-one.

---

## 2. Entrada y salida — stdio.h

### 2.1 scanf — formatos de lectura

| Formato | Lee |
|---|---|
| `%d` | `int` |
| `%ld` | `long` |
| `%lld` | `long long` |
| `%f` | `float` |
| `%lf` | `double` |
| `%c` | un carácter (NO salta espacios ni `\n`) |
| ` %c` | con espacio adelante: salta blancos y luego lee char |
| `%s` | cadena hasta espacio o `\n` (no incluye el espacio) |
| `%[^\n]` | línea completa hasta `\n` |

`scanf` devuelve la cantidad de elementos leídos correctamente, o `EOF` si terminó la entrada. Útil para bucles:

```c
int x;
while (scanf("%d", &x) == 1) { ... }              // hasta EOF
while (scanf("%d", &x) == 1 && x != -1) { ... }   // hasta centinela
```

### 2.2 printf — formatos de salida

| Formato | Imprime |
|---|---|
| `%d` | entero decimal |
| `%5d` | entero ancho 5 (padding con espacios a la izquierda) |
| `%-5d` | entero ancho 5 alineado a la izquierda |
| `%05d` | entero ancho 5 relleno con ceros |
| `%.2f` | flotante con 2 decimales |
| `%10.3f` | flotante ancho 10, 3 decimales |
| `%c` `%s` | carácter / cadena |
| `%%` | el carácter `%` literal |
| `%ld` | imprimir long |
| `%lld` | imprimir long long |

### 2.3 Lectura carácter a carácter

Útil cuando los problemas tienen caracteres pegados sin espacios:

```c
int c;
while ((c = getchar()) != EOF) {
    if (c == '\n') break;        // fin de línea
    // procesar c (es un int, contiene un char)
}
```

### 2.4 fgets — línea segura

```c
char buf[1024];
fgets(buf, sizeof(buf), stdin);
buf[strcspn(buf, "\n")] = '\0';   // quita el \n del final
```

### 2.5 Trampa clásica del `\n` en buffer

Después de `scanf("%d", &n)` queda un `\n` en el buffer. Si después haces `scanf("%c", &c)` te leerá ese `\n` en lugar del char esperado.

**Solución:** usa `scanf(" %c", &c)` (con un espacio antes del `%c`).

---

## 3. string.h — manejo de cadenas

### 3.1 Tabla completa de funciones

| Función | Descripción y retorno |
|---|---|
| `strlen(s)` | Largo de `s` sin contar `\0`. Retorna `size_t`. |
| `strcpy(d, s)` | Copia `s` en `d` (incluye el `\0`). |
| `strncpy(d, s, n)` | Copia hasta `n` chars. *No siempre pone `\0`.* |
| `strcat(d, s)` | Concatena `s` al final de `d`. |
| `strncat(d, s, n)` | Concatena hasta `n` chars de `s`. |
| `strcmp(a, b)` | `0` si iguales, `<0` si `a<b`, `>0` si `a>b`. Lexicográfico. |
| `strncmp(a, b, n)` | Compara los primeros `n` caracteres. |
| `strchr(s, c)` | Puntero a la 1ra aparición de `c` en `s`, o `NULL`. |
| `strrchr(s, c)` | Puntero a la última aparición. |
| `strstr(s, sub)` | Puntero a la 1ra ocurrencia de `sub` en `s`, o `NULL`. |
| `strtok(s, d)` | Divide `s` por delimitadores `d`. *Modifica `s`.* |
| `strcspn(s, r)` | Largo del prefijo de `s` sin chars de `r`. |
| `strspn(s, r)` | Largo del prefijo con *solo* chars de `r`. |
| `memcpy(d, s, n)` | Copia `n` bytes (sin solapamiento). |
| `memmove(d, s, n)` | Copia `n` bytes (permite solapamiento). |
| `memset(p, v, n)` | Rellena `n` bytes con valor `v`. |
| `memcmp(a, b, n)` | Compara `n` bytes; `0` si iguales. |

### 3.2 Patrones de uso frecuentes

**Comparar cadenas (¡nunca con `==`!):**
```c
if (strcmp(a, b) == 0) { /* iguales */ }
if (strcmp(a, b) < 0)  { /* a viene antes que b */ }
```

**Buscar subcadena:**
```c
char *p = strstr(linea, "ERROR");
if (p != NULL) {
    int posicion = p - linea;     // índice donde aparece
}
```

**Partir por delimitador:**
```c
char s[] = "uno,dos,tres";
char *tok = strtok(s, ",");
while (tok != NULL) {
    printf("%s\n", tok);
    tok = strtok(NULL, ",");      // OJO: NULL después de la 1ra llamada
}
```

**Inicializar arreglo entero a 0 o -1 rápido:**
```c
int v[100];
memset(v, 0, sizeof(v));    // todo a 0     OK
memset(v, -1, sizeof(v));   // todo a -1    OK
// memset trabaja BYTE A BYTE; solo 0 y -1 funcionan para int.
// Para otros valores: usa un for normal.
```

**Concatenar cadenas:**
```c
char dest[100] = "Hola ";
strcat(dest, "mundo");     // dest = "Hola mundo"
```

**Encontrar la última ocurrencia de un carácter (ej: extensión de archivo):**
```c
char *ext = strrchr("documento.pdf", '.');
if (ext != NULL) printf("Extension: %s\n", ext);  // ".pdf"
```

---

## 4. Clasificar caracteres sin ctype.h

Como solo tienes `string.h` y `math.h`, debes implementar a mano lo que normalmente hace `ctype.h`:

```c
int es_digito(char c) { return c >= '0' && c <= '9'; }
int es_min   (char c) { return c >= 'a' && c <= 'z'; }
int es_may   (char c) { return c >= 'A' && c <= 'Z'; }
int es_letra (char c) { return es_min(c) || es_may(c); }
int es_alfanum(char c){ return es_letra(c) || es_digito(c); }
int es_vocal (char c) {
    char m = (c >= 'A' && c <= 'Z') ? c + 32 : c;  // a minúscula
    return m=='a' || m=='e' || m=='i' || m=='o' || m=='u';
}

// Convertir char a int  ('5' -> 5):
int dig = c - '0';

// Convertir int a char  (5 -> '5'):
char ch = i + '0';

// Cambiar mayus <-> minus  (la diferencia ASCII es 32):
char a_min(char c) { return es_may(c) ? c + 32 : c; }
char a_may(char c) { return es_min(c) ? c - 32 : c; }
```

> **Truco ASCII:** la diferencia entre `'a'` y `'A'` es exactamente **32**, y `'9' - '0'` es **9**. Estos dos hechos resuelven la mayoría de problemas con texto.

---

## 5. math.h — funciones matemáticas

| Función | Descripción |
|---|---|
| `sqrt(x)` | Raíz cuadrada (devuelve `double`). |
| `pow(b, e)` | $b^e$, devuelve `double`. |
| `fabs(x)` | Valor absoluto en `double`. |
| `abs(x)` | Valor absoluto entero. |
| `ceil(x)` | Redondeo hacia arriba. |
| `floor(x)` | Redondeo hacia abajo. |
| `round(x)` | Redondeo al más cercano. |
| `fmod(x, y)` | Resto de `x/y` en `double`. |
| `log(x)` | Logaritmo natural (base $e$). |
| `log10(x)` | Logaritmo base 10. |
| `log2(x)` | Logaritmo base 2. |
| `exp(x)` | $e^x$. |
| `sin(x)`, `cos(x)`, `tan(x)` | Trigonométricas, `x` en radianes. |
| `atan2(y, x)` | Ángulo del vector $(x, y)$, más seguro que `atan`. |
| `M_PI` | Constante $\pi$. |

> **OJO:** `pow(2, 3)` devuelve `8.0` (double), no `8`. Para enteros pequeños es más seguro un loop, o castear así: `(int)(pow(2, 3) + 0.5)`.

---

## 6. Operadores esenciales

| Operador | Significado |
|---|---|
| `%` | Módulo (resto división entera). `7 % 3 = 1`. |
| `/` | División. Si ambos son `int`, es entera. |
| `&` | Dirección de variable: `&x`. |
| `*` | Desreferenciar puntero: `*p`. |
| `&&` `\|\|` | AND / OR lógico (con cortocircuito). |
| `==` `!=` | Igual / distinto. |
| `?:` | Ternario: `cond ? si_true : si_false`. |
| `(tipo)` | Cast: `(double)a / b`. |
| `sizeof` | Tamaño en bytes en tiempo de compilación. |
| `++` `--` | Incrementar / decrementar. |
| `<<` `>>` | Shift de bits. |
| `&` `\|` `^` | AND / OR / XOR bit a bit. |
| `~` | NOT bit a bit. |

> **Tip — división entera vs real:** `5 / 2` es `2`, pero `5 / 2.0` es `2.5`. Para forzar resultado real: `(double)a / b`.

### 6.1 Operador ternario — el if/else en una línea

```c
int max = (a > b) ? a : b;
int absoluto = (x >= 0) ? x : -x;
const char *resultado = (puntos > 50) ? "GANA" : "PIERDE";
```

---

## 7. Punteros

### 7.1 Lo esencial

```c
int x = 10;
int *p = &x;        // p guarda la dirección de x
printf("%d", *p);   // 10  (desreferencia: el valor)
*p = 20;            // x ahora vale 20
```

### 7.2 Pasar por referencia (swap)

C pasa todo por valor. Para que una función modifique algo, hay que pasarle un puntero:

```c
void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}
// Llamada:  swap(&x, &y);
```

### 7.3 Arreglo == puntero

```c
int v[5] = {10, 20, 30, 40, 50};
int *p = v;             // p apunta a v[0]
*(p + 2) == v[2];       // ambos valen 30
// v[i] es lo mismo que *(v + i)
```

### 7.4 Aritmética de punteros

```c
int v[] = {10, 20, 30, 40};
int *p = v;
p++;                // ahora apunta a v[1]
printf("%d", *p);   // 20

// Recorrer arreglo con puntero:
for (int *q = v; q < v + 4; q++)
    printf("%d ", *q);
```

---

## 8. Matrices estáticas

### 8.1 Declaración y lectura

```c
int M[505][505];        // global -> inicia en 0
int N, C;
scanf("%d %d", &N, &C);
for (int i = 0; i < N; i++)
    for (int j = 0; j < C; j++)
        scanf("%d", &M[i][j]);
```

### 8.2 Recorrido completo

```c
for (int i = 0; i < N; i++) {
    for (int j = 0; j < C; j++) {
        // M[i][j] es la celda en fila i, columna j
    }
}
```

### 8.3 Inicializar a un valor

```c
// A 0 (rápido, con memset):
int M[505][505];
memset(M, 0, sizeof(M));

// A otro valor (con doble for):
for (int i = 0; i < N; i++)
    for (int j = 0; j < C; j++)
        M[i][j] = -1;
```

> **Tip:** declara matrices grandes como **variable global**. Se inicializan en 0 automáticamente y no consumen stack (donde podrías tener stack overflow).

---

## 9. Recorridos de matriz

### 9.1 Vecinos en 4 direcciones (arriba, abajo, izquierda, derecha)

Patrón clásico para detectar mínimos/máximos locales en una grilla:

```c
int dx[] = {-1, 1,  0, 0};
int dy[] = { 0, 0, -1, 1};

// Para cada celda interior (i, j) revisar vecinos:
for (int k = 0; k < 4; k++) {
    int ni = i + dx[k];
    int nj = j + dy[k];
    if (ni >= 0 && ni < N && nj >= 0 && nj < M) {
        // celda válida: comparar M[i][j] con M[ni][nj]
    }
}
```

### 9.2 Vecinos en 8 direcciones (incluye diagonales)

Patrón para promedios o detección de anomalías locales:

```c
int dx[] = {-1, -1, -1,  0, 0,  1, 1, 1};
int dy[] = {-1,  0,  1, -1, 1, -1, 0, 1};

// Promedio de los 8 vecinos (i,j NO debe estar en borde):
int suma = 0;
for (int k = 0; k < 8; k++)
    suma += M[i + dx[k]][j + dy[k]];
double prom = suma / 8.0;

// Para evitar bordes:
for (int i = 1; i < N - 1; i++)
    for (int j = 1; j < M - 1; j++) { ... }
```

### 9.3 Recorrido por filas / columnas / diagonales

```c
// Por filas (lo normal):
for (int i = 0; i < N; i++)
    for (int j = 0; j < M; j++) ...

// Por columnas (invierte el orden de los for):
for (int j = 0; j < M; j++)
    for (int i = 0; i < N; i++) ...

// Diagonal principal: i == j
for (int i = 0; i < N; i++) printf("%d ", M[i][i]);

// Diagonal secundaria: i + j == N - 1
for (int i = 0; i < N; i++) printf("%d ", M[i][N - 1 - i]);
```

### 9.4 Todas las diagonales paralelas a la principal

```c
for (int d = -(N - 1); d < N; d++) {
    for (int i = 0; i < N; i++) {
        int j = i - d;
        if (j >= 0 && j < N)
            printf("%d ", M[i][j]);
    }
    printf("\n");
}
```

### 9.5 Recorrido en espiral

```c
int top = 0, bot = N - 1, lef = 0, rig = M - 1;
while (top <= bot && lef <= rig) {
    for (int j = lef; j <= rig; j++) printf("%d ", M[top][j]);
    top++;
    for (int i = top; i <= bot; i++) printf("%d ", M[i][rig]);
    rig--;
    if (top <= bot) {
        for (int j = rig; j >= lef; j--) printf("%d ", M[bot][j]);
        bot--;
    }
    if (lef <= rig) {
        for (int i = bot; i >= top; i--) printf("%d ", M[i][lef]);
        lef++;
    }
}
```

### 9.6 Trasponer matriz cuadrada (in-place)

```c
for (int i = 0; i < N; i++)
    for (int j = i + 1; j < N; j++) {
        int t = M[i][j];
        M[i][j] = M[j][i];
        M[j][i] = t;
    }
```

### 9.7 Rotar matriz 90° en sentido horario

```c
// En matriz auxiliar R:
int R[505][505];
for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++)
        R[j][N - 1 - i] = M[i][j];
```

---

## 10. Grillas de caracteres

Una **grilla de chars** es una matriz donde cada celda es un carácter. Se lee con `scanf("%s", G[i])` porque cada fila es una cadena pegada sin espacios.

### 10.1 Lectura

```c
char G[55][55];           // tamaño según problema (R, C ≤ 50)
int R, C;
scanf("%d %d", &R, &C);
for (int i = 0; i < R; i++)
    scanf("%s", G[i]);    // %s lee toda la fila como string
// G[i][j] = caracter en posición (i, j)
```

### 10.2 Detectar inicio de palabra (horizontal)

Una palabra horizontal **empieza** en `(i, j)` si:

- `G[i][j]` no es bloqueado (`'#'`).
- `j == 0`, o bien `G[i][j-1]` es bloqueado.

Y **termina** antes del próximo `'#'` o del borde:

```c
char palabra[55];
int len = 0;
while (j + len < C && G[i][j + len] != '#') {
    palabra[len] = G[i][j + len];
    len++;
}
palabra[len] = '\0';
// Para palabras verticales: usa G[i+len][j] e itera con i+len < R
```

### 10.3 Buscar mínimo lexicográfico entre todas las palabras

```c
char mejor[1000] = "";
int primera = 1;
// Cada vez que encuentres una palabra válida:
if (primera || strcmp(palabra, mejor) < 0) {
    strcpy(mejor, palabra);
    primera = 0;
}
// Al final: printf("%s\n", mejor);
```

### 10.4 Escalar grilla (cada char se vuelve un bloque ZR × ZC)

```c
for (int i = 0; i < R; i++) {
    for (int zr = 0; zr < ZR; zr++) {       // ZR copias de cada fila
        for (int j = 0; j < C; j++)
            for (int zc = 0; zc < ZC; zc++) // ZC copias de cada char
                putchar(G[i][j]);
        putchar('\n');
    }
}
```

### 10.5 Contar caracteres de cada tipo

```c
int cnt_letras = 0, cnt_digitos = 0, cnt_otros = 0;
for (int i = 0; i < R; i++) {
    for (int j = 0; j < C; j++) {
        char c = G[i][j];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) cnt_letras++;
        else if (c >= '0' && c <= '9') cnt_digitos++;
        else cnt_otros++;
    }
}
```

---

## 11. Filtros sobre vectores

### 11.1 Iteración por paridad de índice

```c
// Solo índices pares (0, 2, 4, ...):
for (int i = 0; i < N; i += 2) ...

// Solo índices impares (1, 3, 5, ...):
for (int i = 1; i < N; i += 2) ...

// Equivalente con if dentro del for normal:
if (i % 2 == 0) // par
if (i % 2 != 0) // impar
```

### 11.2 Filtros por valor

```c
if (v[i] % 2 == 0) ...    // valor par
if (v[i] % K == 0) ...    // valor múltiplo de K
if (v[i] > U)      ...    // valor sobre umbral
```

### 11.3 Combinar filtros (índice + valor)

```c
int suma = 0, cant = 0;
for (int i = 0; i < N; i += 2) {           // índice par
    if (v[i] % 2 != 0 && v[i] % K == 0) {  // impar y múltiplo de K
        suma += v[i];
        cant++;
    }
}
```

> **División entera importa:** `N/4` con `N=10` da `2`, no `2.5`. Lee bien si el problema pide `>` o `>=`.

---

## 12. Procesar cadenas char por char

Patrón general:

1. Leer la cadena con `scanf("%s", s)` o `fgets`.
2. Calcular `strlen(s)` *una sola vez* (guardarlo en `len`).
3. Recorrer con `for (int i = 0; i < len; i++)`.
4. Decidir según `i%2` y/o el valor de `s[i]`.

```c
char s[105];
scanf("%s", s);
int len = strlen(s);
int suma = 0;
for (int i = 0; i < len; i++) {
    if (s[i] >= '0' && s[i] <= '9') {     // es dígito
        int dig = s[i] - '0';             // char a int
        // ... aplicar regla según la posición i ...
    }
    // los demás caracteres (letras, etc.) se ignoran
}
```

---

## 13. Matriz de adyacencia (grafos)

Representación de un grafo donde `G[i][j]` es el peso del arco $i \to j$, y `0` significa "no hay conexión".

### 13.1 Lectura

```c
int G[105][105];
int N;
scanf("%d", &N);
for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++)
        scanf("%d", &G[i][j]);
```

### 13.2 Verificar trayectoria de K nodos

```c
int K, ruta[505];
scanf("%d", &K);
for (int i = 0; i < K; i++) scanf("%d", &ruta[i]);

// Si los índices son 1-based en el enunciado:
for (int i = 0; i < K; i++) ruta[i]--;

int total = 0, valida = 1;
for (int i = 0; i < K - 1; i++) {
    int u = ruta[i], v = ruta[i + 1];
    if (G[u][v] == 0) { valida = 0; break; }    // falta ida
    if (G[v][u] == 0) { valida = 0; break; }    // falta vuelta
    total += G[u][v] + G[v][u];                 // suma ida y vuelta
}
```

> **Índices 1-based vs 0-based:** lee bien el enunciado. Si las estaciones se numeran del 1 al $N$, debes restar 1 al leerlas para usar el arreglo desde 0.

### 13.3 Detectar arcos salientes / entrantes

```c
// Cuántos arcos salen del nodo u:
int salen = 0;
for (int j = 0; j < N; j++)
    if (G[u][j] > 0) salen++;

// Cuántos arcos entran al nodo v:
int entran = 0;
for (int i = 0; i < N; i++)
    if (G[i][v] > 0) entran++;
```

---

## 14. Structs

Útiles cuando un problema describe **objetos con varios atributos** (cartas con número y palo, sensores con coordenadas y nivel, lecturas con tiempo y velocidad, etc.).

### 14.1 Sintaxis básica

```c
struct Carta {
    char numero;    // 'A','K','Q','J','T','9','8','7'
    char palo;      // 'S','H','D','C'
};

struct Carta c;
c.numero = 'A';
c.palo   = 'S';

struct Carta mano[400];   // arreglo de structs
mano[0].numero = 'K';
```

### 14.2 typedef — evitar repetir "struct"

```c
typedef struct {
    char numero;
    char palo;
} Carta;

Carta c;            // sin escribir "struct"
Carta mano[400];
```

### 14.3 Acceso por puntero: `->` versus `.`

```c
Carta c;
Carta *p = &c;

c.numero  = 'A';    // acceso directo: punto
p->numero = 'K';    // acceso por puntero: flecha
// p->numero es lo mismo que (*p).numero
```

### 14.4 Pasar struct a función

```c
// Por valor (se copia, función NO la modifica):
int valor_carta(Carta c) { return c.numero - '0'; }

// Por puntero (más eficiente, función PUEDE modificarla):
void cambiar(Carta *c) { c->numero = 'K'; }

// Llamadas:
int v = valor_carta(c);
cambiar(&c);
```

### 14.5 Ejemplo: tabla de valores con switch

Cuando un atributo discreto (un char, un código) determina un valor, `switch` es más limpio que ifs encadenados:

```c
int valor(char num, int dominante) {
    switch (num) {
        case 'A': return 11;
        case 'K': return 4;
        case 'Q': return 3;
        case 'J': return dominante ? 20 : 2;
        case 'T': return 10;
        case '9': return dominante ? 14 : 0;
        default:  return 0;     // '8', '7' u otro
    }
}
```

> Si el problema solo te pide *contar* o *sumar* sobre los objetos, muchas veces **no necesitas guardar todos en un arreglo**: lees cada uno, lo procesas y descartas. Usa structs solo si necesitas *volver a recorrer* los datos después.

---

## 15. Múltiples casos de prueba

### 15.1 Hasta valor centinela

```c
int n;
while (scanf("%d", &n) == 1 && n != -1) {   // -1 termina entrada
    // procesar caso de tamaño n
}
```

### 15.2 Hasta EOF

```c
int x;
while (scanf("%d", &x) == 1) {
    // procesar x
}
// scanf devuelve EOF cuando se acaba la entrada
```

### 15.3 Patrón "valor previo" (cálculo de distancia, diferencias)

Cuando cada lectura usa información de la **lectura anterior**:

```c
int prev = 0;
long total = 0;
for (int i = 0; i < n; i++) {
    int s, t;
    scanf("%d %d", &s, &t);
    total += (long)s * (t - prev);    // usa diferencia con previo
    prev = t;                          // actualiza para la siguiente iteración
}
```

### 15.4 Cantidad fija de casos

```c
int T;
scanf("%d", &T);
for (int caso = 1; caso <= T; caso++) {
    // procesar caso #caso
    printf("Case %d: ...\n", caso);
}
```

---

## 16. Esqueletos por tipo de ejercicio

Cada esqueleto es una plantilla genérica. Lo único que cambia entre ejercicios es **la condición del `if`**. El resto (lectura, recorrido, salida) se mantiene igual.

### 16.1 Vector / arreglo 1D

**Cuándo usarlo:** filtros por índice, suma con condiciones, múltiplos, paridad.

```c
#include <stdio.h>
#include <string.h>
#include <math.h>

int v[100005];
int N;

int main(void) {
    scanf("%d", &N);
    for (int i = 0; i < N; i++)
        scanf("%d", &v[i]);

    int suma = 0, cant = 0;
    for (int i = 0; i < N; i++) {

        // --- condiciones típicas ---
        // if (i % 2 == 0)          índice par
        // if (i % 2 != 0)          índice impar
        // if (v[i] % K == 0)       múltiplo de K
        // if (v[i] % 2 != 0)       valor impar
        // if (v[i] > U)            sobre umbral

        if (/* condición */) {
            suma += v[i];
            cant++;
        }
    }

    printf("%d\n", suma);
    return 0;
}
```

**Ejemplo concreto — suma valores impares en índices pares múltiplos de K:**

```c
int suma = 0, cant = 0;
for (int i = 0; i < N; i += 2) {
    if (v[i] % 2 != 0 && v[i] % K == 0) {
        suma += v[i];
        cant++;
    }
}
const char *estado = (suma > U && cant > N/4) ? "INESTABLE" : "ESTABLE";
printf("SUMA: %d - %s\n", suma, estado);
```

### 16.2 String / cadena (char por char)

**Cuándo usarlo:** transformar según posición, extraer dígitos, contar, filtrar letras.

```c
#include <stdio.h>
#include <string.h>

char s[100005];

int main(void) {
    scanf("%s", s);
    int len = strlen(s);    // calcular UNA sola vez
    int suma = 0;

    for (int i = 0; i < len; i++) {
        char c = s[i];

        // --- clasificar el carácter ---
        // c >= '0' && c <= '9'   es dígito
        // c >= 'a' && c <= 'z'   minúscula
        // c >= 'A' && c <= 'Z'   mayúscula

        if (c >= '0' && c <= '9') {
            int dig = c - '0';      // char -> int

            // --- transformar según posición ---
            if (i % 2 == 0) suma += dig * 3;    // índice par
            else            suma += dig;        // índice impar
        }
    }

    printf("%d\n", suma);
    return 0;
}
```

**Ejemplo concreto — filtro de integridad de mensajes:**

```c
char s[105];
scanf("%s", s);
int suma = 0;
int len = strlen(s);
for (int i = 0; i < len; i++) {
    if (s[i] >= '0' && s[i] <= '9') {
        int dig = s[i] - '0';
        if (i % 2 == 0) suma += dig * 3;
        else            suma += dig;
    }
    // letras y otros chars: ignorar
}
printf("%d\n", suma);
```

### 16.3 Matriz de enteros (vecinos)

**Cuándo usarlo:** detectar mínimos/máximos locales, promedios de vecinos, propagación.

```c
#include <stdio.h>
#include <string.h>

int M[505][505];
int N, C;

// vecinos 4 direcciones (arriba abajo izq der)
int dx4[] = {-1, 1,  0, 0};
int dy4[] = { 0, 0, -1, 1};

// vecinos 8 direcciones (incluye diagonales)
int dx8[] = {-1,-1,-1, 0, 0, 1, 1, 1};
int dy8[] = {-1, 0, 1,-1, 1,-1, 0, 1};

int main(void) {
    scanf("%d %d", &N, &C);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < C; j++)
            scanf("%d", &M[i][j]);

    int resp = 0;

    // --- recorrido con vecinos 4-dir ---
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < C; j++) {
            int ok = 1;
            for (int k = 0; k < 4; k++) {
                int ni = i + dx4[k];
                int nj = j + dy4[k];
                if (ni < 0 || ni >= N || nj < 0 || nj >= C) continue;
                if (M[ni][nj] >= M[i][j]) ok = 0;
            }
            if (ok) resp++;
        }
    }

    printf("%d\n", resp);
    return 0;
}
```

**Ejemplo concreto — núcleos energéticos (estricto mayor que vecinos 4-dir):**

```c
int es_nucleo(int i, int j) {
    for (int k = 0; k < 4; k++) {
        int ni = i + dx4[k];
        int nj = j + dy4[k];
        if (ni >= 0 && ni < N && nj >= 0 && nj < M &&
            M[ni][nj] >= M[i][j])
            return 0;
    }
    return 1;
}
```

**Ejemplo concreto — promedio 8-dir solo en celdas interiores (anomalías):**

```c
int U;  // umbral
int anomalias = 0;
for (int i = 1; i < N - 1; i++) {
    for (int j = 1; j < C - 1; j++) {
        int suma = 0;
        for (int k = 0; k < 8; k++)
            suma += M[i + dx8[k]][j + dy8[k]];
        double prom = suma / 8.0;

        if (M[i][j] > prom && M[i][j] > U)
            anomalias++;
    }
}
printf("%d\n", anomalias);
```

### 16.4 Grilla de caracteres

**Cuándo usarlo:** crossword, búsqueda de palabras horizontales/verticales, escalado, conteo.

```c
#include <stdio.h>
#include <string.h>

char G[55][55];
int R, C;

int main(void) {
    scanf("%d %d", &R, &C);
    for (int i = 0; i < R; i++)
        scanf("%s", G[i]);

    char mejor[1000] = "";
    int primera = 1;

    // --- buscar palabras horizontales ---
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (G[i][j] == '#') continue;
            if (j > 0 && G[i][j - 1] != '#') continue;

            char palabra[55];
            int len = 0;
            while (j + len < C && G[i][j + len] != '#') {
                palabra[len] = G[i][j + len];
                len++;
            }
            palabra[len] = '\0';
            if (len < 2) continue;

            if (primera || strcmp(palabra, mejor) < 0) {
                strcpy(mejor, palabra);
                primera = 0;
            }
        }
    }

    // --- buscar palabras verticales (misma lógica, ejes invertidos) ---
    for (int j = 0; j < C; j++) {
        for (int i = 0; i < R; i++) {
            if (G[i][j] == '#') continue;
            if (i > 0 && G[i - 1][j] != '#') continue;

            char palabra[55];
            int len = 0;
            while (i + len < R && G[i + len][j] != '#') {
                palabra[len] = G[i + len][j];
                len++;
            }
            palabra[len] = '\0';
            if (len < 2) continue;

            if (primera || strcmp(palabra, mejor) < 0) {
                strcpy(mejor, palabra);
                primera = 0;
            }
        }
    }

    printf("%s\n", mejor);
    return 0;
}
```

**Ejemplo concreto — escalar grilla a tamaño ZR × ZC (Mirko):**

```c
int R, C, ZR, ZC;
scanf("%d %d %d %d", &R, &C, &ZR, &ZC);
for (int i = 0; i < R; i++)
    scanf("%s", G[i]);

for (int i = 0; i < R; i++) {
    for (int zr = 0; zr < ZR; zr++) {
        for (int j = 0; j < C; j++)
            for (int zc = 0; zc < ZC; zc++)
                putchar(G[i][j]);
        putchar('\n');
    }
}
```

### 16.5 Grafo / matriz de adyacencia

**Cuándo usarlo:** verificar trayectorias, sumar pesos, validar conexiones.

```c
#include <stdio.h>
#include <string.h>

int G[105][105];
int N;

int main(void) {
    scanf("%d", &N);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            scanf("%d", &G[i][j]);

    int K;
    scanf("%d", &K);
    int ruta[505];
    for (int i = 0; i < K; i++) {
        scanf("%d", &ruta[i]);
        ruta[i]--;    // convertir 1-based a 0-based
    }

    int total = 0, valida = 1;
    for (int i = 0; i < K - 1; i++) {
        int u = ruta[i], v = ruta[i + 1];
        if (G[u][v] == 0) { valida = 0; break; }
        if (G[v][u] == 0) { valida = 0; break; }
        total += G[u][v] + G[v][u];
    }

    if (valida) printf("SEGURA - %d\n", total);
    else        printf("INVALIDA\n");
    return 0;
}
```

### 16.6 Struct para objetos

**Cuándo usarlo:** problemas con objetos de varios atributos, tablas de valores discretos.

```c
#include <stdio.h>
#include <string.h>

typedef struct {
    char numero;
    char palo;
} Carta;

int calcular_valor(char num, int dominante) {
    switch (num) {
        case 'A': return 11;
        case 'K': return 4;
        case 'Q': return 3;
        case 'J': return dominante ? 20 : 2;
        case 'T': return 10;
        case '9': return dominante ? 14 : 0;
        default:  return 0;
    }
}

int main(void) {
    int N; char B;
    scanf("%d %c", &N, &B);

    int total = 0;
    for (int i = 0; i < 4 * N; i++) {
        char num, palo;
        scanf(" %c%c", &num, &palo);
        total += calcular_valor(num, palo == B);
    }

    printf("%d\n", total);
    return 0;
}
```

### 16.7 Múltiples casos / EOF

```c
#include <stdio.h>

// hasta EOF:
int x;
while (scanf("%d", &x) == 1) {
    // procesar x
}

// hasta centinela:
int n;
while (scanf("%d", &n) == 1 && n != -1) {
    for (int i = 0; i < n; i++) {
        // leer datos del caso
    }
}

// patrón "valor previo":
int prev = 0;
long total = 0;
for (int i = 0; i < n; i++) {
    int s, t;
    scanf("%d %d", &s, &t);
    total += (long)s * (t - prev);
    prev = t;
}
printf("%ld\n", total);
```

---

## 17. Funciones reutilizables

Estas son funciones genéricas que sirven para múltiples ejercicios. Cópialas y ajústalas según necesites.

### 17.1 Mínimo, máximo, valor absoluto

```c
int min_int(int a, int b) { return (a < b) ? a : b; }
int max_int(int a, int b) { return (a > b) ? a : b; }
int abs_int(int x)        { return (x < 0) ? -x : x; }
```

### 17.2 Mínimo / máximo de un arreglo

```c
int min_arr(int v[], int n) {
    int m = v[0];
    for (int i = 1; i < n; i++)
        if (v[i] < m) m = v[i];
    return m;
}

int max_arr(int v[], int n) {
    int m = v[0];
    for (int i = 1; i < n; i++)
        if (v[i] > m) m = v[i];
    return m;
}

// Versión que devuelve también el índice:
int min_idx(int v[], int n) {
    int idx = 0;
    for (int i = 1; i < n; i++)
        if (v[i] < v[idx]) idx = i;
    return idx;
}
```

### 17.3 Suma y promedio de arreglo

```c
long sumar(int v[], int n) {
    long s = 0;
    for (int i = 0; i < n; i++) s += v[i];
    return s;
}

double promedio(int v[], int n) {
    long s = sumar(v, n);
    return (double)s / n;
}
```

### 17.4 Contar elementos que cumplen condición

```c
int contar_pares(int v[], int n) {
    int c = 0;
    for (int i = 0; i < n; i++)
        if (v[i] % 2 == 0) c++;
    return c;
}

int contar_mayores_que(int v[], int n, int x) {
    int c = 0;
    for (int i = 0; i < n; i++)
        if (v[i] > x) c++;
    return c;
}
```

### 17.5 Verificar si un valor está en el arreglo

```c
int esta_en(int v[], int n, int x) {
    for (int i = 0; i < n; i++)
        if (v[i] == x) return 1;
    return 0;
}

// Versión que devuelve el índice (-1 si no está):
int indice_de(int v[], int n, int x) {
    for (int i = 0; i < n; i++)
        if (v[i] == x) return i;
    return -1;
}
```

### 17.6 Invertir arreglo

```c
void invertir(int v[], int n) {
    for (int i = 0; i < n / 2; i++) {
        int t = v[i];
        v[i] = v[n - 1 - i];
        v[n - 1 - i] = t;
    }
}
```

### 17.7 Funciones para strings

```c
// Invertir cadena in-place:
void invertir_str(char s[]) {
    int n = strlen(s);
    for (int i = 0; i < n / 2; i++) {
        char t = s[i];
        s[i] = s[n - 1 - i];
        s[n - 1 - i] = t;
    }
}

// Convertir toda la cadena a minúsculas:
void a_minusculas(char s[]) {
    for (int i = 0; s[i] != '\0'; i++)
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] += 32;
}

// Convertir toda la cadena a mayúsculas:
void a_mayusculas(char s[]) {
    for (int i = 0; s[i] != '\0'; i++)
        if (s[i] >= 'a' && s[i] <= 'z')
            s[i] -= 32;
}

// Verificar si dos cadenas son iguales (ignorando mayúsculas):
int iguales_sin_caps(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        char ca = (a[i] >= 'A' && a[i] <= 'Z') ? a[i] + 32 : a[i];
        char cb = (b[i] >= 'A' && b[i] <= 'Z') ? b[i] + 32 : b[i];
        if (ca != cb) return 0;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

// Contar ocurrencias de un carácter en cadena:
int contar_char(const char *s, char c) {
    int cnt = 0;
    for (int i = 0; s[i] != '\0'; i++)
        if (s[i] == c) cnt++;
    return cnt;
}

// Verificar si la cadena es palíndromo:
int es_palindromo(const char *s) {
    int n = strlen(s);
    for (int i = 0; i < n / 2; i++)
        if (s[i] != s[n - 1 - i]) return 0;
    return 1;
}

// Eliminar todos los espacios de una cadena (in-place):
void quitar_espacios(char s[]) {
    int j = 0;
    for (int i = 0; s[i] != '\0'; i++)
        if (s[i] != ' ') s[j++] = s[i];
    s[j] = '\0';
}
```

### 17.8 Funciones matemáticas comunes

```c
// Máximo común divisor (algoritmo de Euclides):
int gcd(int a, int b) {
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Mínimo común múltiplo:
int lcm(int a, int b) {
    return (a / gcd(a, b)) * b;
}

// Verificar si un número es primo:
int es_primo(int n) {
    if (n < 2) return 0;
    if (n < 4) return 1;            // 2 y 3 son primos
    if (n % 2 == 0) return 0;
    for (int i = 3; (long)i * i <= n; i += 2)
        if (n % i == 0) return 0;
    return 1;
}

// Potencia entera (sin pow):
long potencia(int base, int exp) {
    long r = 1;
    for (int i = 0; i < exp; i++) r *= base;
    return r;
}

// Suma de dígitos de un entero:
int suma_digitos(int n) {
    int s = 0;
    if (n < 0) n = -n;
    while (n > 0) { s += n % 10; n /= 10; }
    return s;
}

// Cantidad de dígitos:
int cant_digitos(int n) {
    if (n == 0) return 1;
    int c = 0;
    if (n < 0) n = -n;
    while (n > 0) { c++; n /= 10; }
    return c;
}

// Invertir dígitos de un número:
int invertir_num(int n) {
    int r = 0;
    while (n > 0) {
        r = r * 10 + n % 10;
        n /= 10;
    }
    return r;
}
```

### 17.9 Funciones para matrices

```c
// Sumar todos los elementos:
long sumar_matriz(int M[][505], int N, int C) {
    long s = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < C; j++)
            s += M[i][j];
    return s;
}

// Encontrar máximo y su posición:
void max_matriz(int M[][505], int N, int C, int *vi, int *vj) {
    int mi = 0, mj = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < C; j++)
            if (M[i][j] > M[mi][mj]) { mi = i; mj = j; }
    *vi = mi;
    *vj = mj;
}

// Imprimir matriz:
void imprimir_matriz(int M[][505], int N, int C) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < C; j++)
            printf("%4d ", M[i][j]);
        printf("\n");
    }
}
```

---

## 18. Algoritmos de ordenamiento

### 18.1 Bubble sort — el más fácil de recordar

```c
void bubble(int v[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (v[j] > v[j + 1]) {
                int t = v[j];
                v[j] = v[j + 1];
                v[j + 1] = t;
            }
        }
    }
}
```

### 18.2 Selection sort

```c
void selection(int v[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int mi = i;
        for (int j = i + 1; j < n; j++)
            if (v[j] < v[mi]) mi = j;
        if (mi != i) {
            int t = v[i];
            v[i] = v[mi];
            v[mi] = t;
        }
    }
}
```

### 18.3 Insertion sort (rápido si está casi ordenado)

```c
void insertion(int v[], int n) {
    for (int i = 1; i < n; i++) {
        int x = v[i], j = i - 1;
        while (j >= 0 && v[j] > x) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = x;
    }
}
```

### 18.4 Ordenar de mayor a menor (descendente)

Solo cambia el operador de comparación:

```c
void bubble_desc(int v[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (v[j] < v[j + 1]) {       // < en vez de >
                int t = v[j];
                v[j] = v[j + 1];
                v[j + 1] = t;
            }
}
```

### 18.5 Ordenar las letras de una cadena (orden lexicográfico)

```c
void ordenar_letras(char s[]) {
    int n = strlen(s);
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (s[j] > s[j + 1]) {
                char t = s[j];
                s[j] = s[j + 1];
                s[j + 1] = t;
            }
        }
    }
}
// Uso: ordenar_letras(palabra);
// "hola" -> "ahlo"
```

### 18.6 Ordenar arreglo de strings (bubble + strcmp)

```c
void ordenar_strings(char palabras[][1005], int N) {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - 1 - i; j++) {
            if (strcmp(palabras[j], palabras[j + 1]) > 0) {
                char tmp[1005];
                strcpy(tmp, palabras[j]);
                strcpy(palabras[j], palabras[j + 1]);
                strcpy(palabras[j + 1], tmp);
            }
        }
    }
}
// Uso:
// char palabras[100][1005];
// ... leer N palabras ...
// ordenar_strings(palabras, N);
```

### 18.7 Ordenar arreglo de structs por un campo

```c
typedef struct {
    char nombre[50];
    int edad;
} Persona;

// Ordenar por edad (ascendente):
void ordenar_por_edad(Persona p[], int N) {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - 1 - i; j++) {
            if (p[j].edad > p[j + 1].edad) {
                Persona tmp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = tmp;
            }
        }
    }
}

// Ordenar por nombre (lexicográfico):
void ordenar_por_nombre(Persona p[], int N) {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - 1 - i; j++) {
            if (strcmp(p[j].nombre, p[j + 1].nombre) > 0) {
                Persona tmp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = tmp;
            }
        }
    }
}
```

### 18.8 Tabla comparativa de ordenamientos

| Algoritmo | Peor caso | Caso promedio | Mejor caso |
|---|---|---|---|
| Bubble sort | $O(n^2)$ | $O(n^2)$ | $O(n)$ con flag de optimización |
| Selection sort | $O(n^2)$ | $O(n^2)$ | $O(n^2)$ |
| Insertion sort | $O(n^2)$ | $O(n^2)$ | $O(n)$ casi ordenado |

Para $N \leq 1000$ cualquiera de los tres sirve. Para $N \leq 10000$ funcionan pero pueden ser lentos. Por encima de eso ya se complica sin `qsort`.

---

## 19. Algoritmos de búsqueda

### 19.1 Búsqueda lineal

Funciona para cualquier arreglo (ordenado o no):

```c
int busqueda_lineal(int v[], int n, int x) {
    for (int i = 0; i < n; i++)
        if (v[i] == x) return i;
    return -1;    // no encontrado
}
```

### 19.2 Búsqueda binaria (solo en arreglos ordenados)

Mucho más rápida ($O(\log n)$) pero el arreglo debe estar ordenado:

```c
int busqueda_binaria(int v[], int n, int x) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (v[mid] == x) return mid;
        else if (v[mid] < x) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}
```

### 19.3 Búsqueda binaria por límite (lower_bound)

Encuentra el primer índice donde `v[i] >= x`:

```c
int lower_bound(int v[], int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (v[mid] < x) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}
```

---

## 20. ASCII útil

| Char | Código | Char | Código | Char | Código |
|---|---|---|---|---|---|
| `'0'` | 48 | `'A'` | 65 | `'a'` | 97 |
| `'9'` | 57 | `'Z'` | 90 | `'z'` | 122 |
| `' '` | 32 | `'\n'` | 10 | `'\0'` | 0 |
| `'\t'` | 9 | `'\r'` | 13 | `'#'` | 35 |

### Trucos esenciales

| Operación | Código |
|---|---|
| Char dígito → int | `c - '0'` |
| Int (0-9) → char dígito | `i + '0'` |
| Mayús → minús | `c \| 32` o `c + 32` |
| Minús → mayús | `c & ~32` o `c - 32` |
| Diferencia entre `'a'` y `'A'` | exactamente `32` |

### Verificaciones rápidas

```c
c >= '0' && c <= '9'    // es dígito
c >= 'a' && c <= 'z'    // minúscula
c >= 'A' && c <= 'Z'    // mayúscula
```

---

## 21. Errores comunes — checklist

Antes de enviar cada ejercicio, revisa:

- [ ] ¿Pusiste `&` en todos los `scanf`? (excepto con `%s` para arreglos de chars)
- [ ] ¿Tu `scanf("%c")` tiene un espacio antes? (`" %c"`)
- [ ] ¿Los índices son 0-based o 1-based? Si el enunciado numera desde 1, resta 1 al leerlos.
- [ ] ¿Tus loops usan `<` y no `<=`? Para `i < N` con $N$ elementos, índice máximo es $N-1$.
- [ ] ¿Estás cuidando los bordes? Para vecinos 8, los $i, j$ válidos son $[1, N-2] \times [1, M-2]$.
- [ ] ¿División entera o real? `3/2 = 1`, no `1.5`. Castea si necesitas decimales.
- [ ] ¿Estás comparando cadenas con `strcmp`? Nunca con `==`.
- [ ] ¿Las cadenas terminan en `\0`? Si las construyes manualmente, agrégalo.
- [ ] ¿Tu `printf` termina con `\n`? Algunos jueces son estrictos.
- [ ] ¿Las variables locales están inicializadas? En C contienen basura si no lo haces.
- [ ] ¿`pow`, `sqrt`, etc. los estás casteando bien? Devuelven `double`.
- [ ] ¿Usas tipos suficientemente grandes? Si la suma puede pasar de $\sim 2 \times 10^9$, usa `long long` con `%lld`.
- [ ] ¿La salida coincide EXACTAMENTE con el formato pedido? Espacios, mayúsculas, signos.
- [ ] ¿`memset` solo lo usas para 0 y -1 cuando son tipos > 1 byte?

### Estrategia para el certamen

1. Lee los 4 problemas primero, identifica el más fácil.
2. Suelen ser los de cadena o filtro de vector — hazlos primero para asegurar puntaje.
3. Luego ataca los de matriz/grafo.
4. Tienes que resolver 3 de 4 para nota 100. El 4to es bonus.
5. Si llevas más de 20 minutos atascado en uno, pasa al siguiente y vuelve después.
6. Antes de enviar, prueba con los ejemplos del enunciado y revisa el formato exacto de salida.

---

## 22. Matrices dinámicas (apéndice)

> **Nota:** para el certamen es preferible usar matrices estáticas globales. Esta sección está solo como referencia por si el tamaño de la matriz es realmente desconocido y no puedes acotarla.

### 22.1 Creación con malloc

```c
// Necesitas stdlib.h para malloc/calloc/free
#include <stdlib.h>

int **crear_matriz(int filas, int cols) {
    int **m = (int **)malloc(filas * sizeof(int *));
    for (int i = 0; i < filas; i++) {
        m[i] = (int *)calloc(cols, sizeof(int));   // calloc inicia en 0
    }
    return m;
}
```

### 22.2 Liberación de memoria

```c
void liberar_matriz(int **m, int filas) {
    for (int i = 0; i < filas; i++)
        free(m[i]);
    free(m);
}
```

### 22.3 Uso completo

```c
int N = 100, C = 200;
int **m = crear_matriz(N, C);

for (int i = 0; i < N; i++)
    for (int j = 0; j < C; j++)
        m[i][j] = i * C + j;

// ... usar la matriz ...

liberar_matriz(m, N);
```

### 22.4 Vector dinámico

```c
int n;
scanf("%d", &n);
int *v = (int *)malloc(n * sizeof(int));
// o con calloc para iniciar en 0:
// int *v = (int *)calloc(n, sizeof(int));

for (int i = 0; i < n; i++) scanf("%d", &v[i]);

// ... usar ...

free(v);
```

### 22.5 String dinámico

```c
char *s = (char *)malloc(1005 * sizeof(char));
scanf("%s", s);
// ... usar ...
free(s);
```

> **Importante:** cada `malloc`/`calloc` debe tener su `free` correspondiente. Si no liberas la memoria, hay memory leak (aunque en certamen el programa termina y el SO la libera, igual es buena práctica).

---

*Fin del documento. Buena suerte en el certamen.*
