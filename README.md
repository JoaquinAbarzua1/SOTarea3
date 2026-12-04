# Tarea 3 — Sistemas Operativos: Simulador de Asignación en Disco

Simulador en **C++17** (entorno UNIX) de gestión de almacenamiento secundario que implementa tres mecanismos de asignación de archivos en disco: **contigua**, **enlazada** e **indexada**.

---

## Requisitos

- Sistema operativo UNIX / Linux
- `g++` con soporte para C++17
- `make`

---

## Compilación

Desde la carpeta `SOTarea3/`:

```bash
make
```

Esto ejecuta:

```bash
g++ -std=c++17 -Wall -Wextra -pthread codigos/main.cpp codigos/parseo.cpp codigos/Disco.cpp codigos/contigua.cpp codigos/enlazada.cpp codigos/indexada.cpp -o fs
```

Para eliminar el ejecutable generado:

```bash
make clean
```

---

## Ejecución y parámetros

```bash
./fs <disco_MB> <bloque_KB> <mecanismo> <min_archivo_KB> <max_archivo_KB>
```

| Parámetro | Unidad / Valores | Descripción |
|---|---|---|
| `disco_MB` | Entero `> 0` (MB) | Tamaño total del disco (`1 MB = 1024 KB`, máximo `1000000 MB`). |
| `bloque_KB` | Entero `> 0` (KB) | Tamaño de cada bloque lógico/físico del disco. |
| `mecanismo` | `1`, `2` o `3` | `1` = Contigua (First-Fit), `2` = Enlazada, `3` = Indexada. |
| `min_archivo_KB` | Entero `> 0` (KB) | Tamaño mínimo para generar archivos aleatorios. |
| `max_archivo_KB` | Entero `> 0` (KB) | Tamaño máximo para generar archivos aleatorios (`min <= max`). |

### Validaciones de entrada
- Exige exactamente 5 argumentos enteros positivos (parseo estricto con `stringstream`: rechaza texto mezclado como `10abc`, decimales, negativos, ceros y *overflow*).
- Límites de seguridad: `MAX_DISCO_MB = 1000000` y `MAX_BLOQUES = 1000000`.
- `bloque_KB` no puede superar el tamaño del disco en KB. Si el disco no es divisible exacto por `bloque_KB`, se muestra un aviso y se descartan los KB sobrantes.
- `min_archivo_KB <= max_archivo_KB` (se permite igualdad para archivos de tamaño fijo) y `max_archivo_KB` no puede superar la capacidad usable en bloques (`total_bloques * bloque_KB`).
- En asignación **indexada** (`3`), el disco debe tener al menos **2 bloques** (1 bloque índice + 1 bloque de datos).

### Ejemplos de uso

```bash
# Corridas comparables (64 bloques visibles en el mapa)
./fs 1 16 1 16 48   # Contigua (First-Fit)
./fs 1 16 2 16 48   # Enlazada
./fs 1 16 3 16 48   # Indexada

# Ejemplo con KB sobrantes (muestra aviso y descarta 224 KB)
./fs 1 400 1 800 800

# Ejemplos de entradas inválidas
./fs 10abc 16 1 16 48
./fs 1 1024 3 16 48
```

---

## Funcionamiento

### 1. Representación lógica del disco
- El disco se modela como un `vector<Bloque>` de tamaño `total_bloques`. Cada `Bloque` almacena su `tipo` (`LIBRE = 0`, `DATOS = 1`, `INDICE = 2`), `idArchivo` (`-1` si está libre), `siguiente` (`-1` si no apunta a otro bloque, usado en enlazada) e `indices` (tabla de bloques de datos, usada en indexada).
- Los archivos activos se registran en un `vector<Archivo>` con ID autoincremental único (`siguiente_id`).
- Cuando `total_bloques <= 64`, se muestra un mapa visual en consola: `[  ]` libre, `[A#]` bloque de datos y `[I#]` bloque índice.

### 2. Mecanismos de asignación y costo de acceso
Dado un archivo y una posición lógica aleatoria `pos_logica_kb` en `[0, tamanio_kb - 1]`, se calcula:
- `bloque_logico = pos_logica_kb / tam_bloque_kb` (`k`)
- `offset_kb = pos_logica_kb % tam_bloque_kb`

| Mecanismo | Estrategia de asignación | Costo de acceso físico | Fragmentación externa |
|---|---|---|---|
| **Contigua (`1`)** | *First-Fit* (primer hueco contiguo suficiente). | Siempre `1` acceso (`bloque_inicio + k`). | Sí (puede impedir asignar aunque haya espacio total libre). |
| **Enlazada (`2`)** | Bloques libres dispersos enlazados mediante `siguiente`. | `k + 1` accesos (recorrido secuencial). | No. |
| **Indexada (`3`)** | `1` bloque índice + `N` bloques de datos (`N + 1` bloques). | Siempre `2` accesos (índice + datos). | No. |

### 3. Flujo de la simulación y término
- Se utiliza una semilla fija (`srand(42)`) para que las pruebas y comparaciones entre mecanismos sean replicables.
- **Cada 2 segundos:** crea un archivo de tamaño aleatorio dentro de `[min_archivo_KB, max_archivo_KB]`.
- **A partir de los 30 segundos, cada 5 segundos:** simula el acceso a una posición lógica aleatoria (mostrando bloque físico, offset y costo) y luego elimina un archivo aleatorio liberando todos sus bloques.
- **Término y estadísticas finales:** la simulación finaliza cuando un archivo no puede ser asignado, distinguiendo entre falta real de espacio y fragmentación externa (en contigua). Al cerrar se muestran el tiempo simulado, motivo de término, archivos creados/eliminados/activos, uso del disco (desglosando datos e índice en indexada), estadísticas de accesos físicos (total, promedio, mínimo y máximo) y registro de huecos/bloques libres dispersos.
