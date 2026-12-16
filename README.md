# ie0411-fpga-placement

Proyecto del diseño de un algoritmo de placement en una FPGA, realizado para el
curso IE0411: Diseño VLSI, de la Escuela de Ingeniería Eléctrica de la
Universidad de Costa Rica.

> - **Estudiantes:**
>   - Daniel Sáenz Obando
>   - Brandon Jiménez Campos
> - **Profesor:** Erick Carvajal Barboza, PhD.
> - **Ciclo:** II–2026

El programa coloca las celdas de un circuito en los sitios de una FPGA con
simulated annealing al estilo de VPR, minimizando el HPWL (half-perimeter
wirelength) y manteniendo el placement legal en todo momento.

## Requisitos

- CMake ≥ 3.12.
- Un compilador de C++ con soporte para C++11 (por ejemplo, GCC o Clang).
- Docker, para ejecutar el evaluador (de ser necesario).
- Bash, para ejecutar `evaluate.sh`.

## Compilar

```bash
cmake -S . -B build && cmake --build build
```

Se genera el ejecutable `build/fpga_place`. Por defecto se compila en modo
Release (`-O3`).

## Ejecutar

```bash
./build/fpga_place <sitemap> <nets> <pl_inicial> <pl_salida> \
                   [semilla] [inner_num] [segundos] [max_degree]
```

Los cuatro primeros argumentos son obligatorios:

| Argumento    | Descripción                                                         |
| ------------ | ------------------------------------------------------------------- |
| `sitemap`    | Archivo `.sitemap` con el tipo de cada sitio de la FPGA.            |
| `nets`       | Archivo `.nets` con las celdas de cada net.                         |
| `pl_inicial` | Archivo `.pl` con las celdas, sus tipos y las posiciones iniciales. |
| `pl_salida`  | Archivo `.pl` donde se escribe el placement.                        |

### Salida

Por la salida estándar el programa imprime el tamaño del grid, el HPWL inicial
y el HPWL final, y escribe el archivo `.pl` de salida con el mismo formato que
el de entrada. Si el placement final resultara peor que el inicial, se escribe
el inicial.

## Evaluar

El `evaluator` es un binario Linux x86-64; se ejecuta con Docker en cualquier
sistema operativo.

1. Iniciar Docker.
2. Evaluar un placement:

```bash
./evaluate.sh <BENCHMARK> <placement_generado.pl>
# ./evaluate.sh FPGA01 outputs/FPGA01/new_FPGA01.pl
```

> La primera ejecución construye la imagen en `docker/Dockerfile`.
