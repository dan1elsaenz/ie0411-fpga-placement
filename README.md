# ie0411-fpga-placement

Repositorio para el proyecto de la implementación de un algoritmo de placement
en una FPGA del curso IE0411 – Diseño VLSI

## Requisitos

- CMake ≥ 3.12.
- Un compilador de C++ con soporte para C++11 (por ejemplo, GCC o Clang).
- Docker, para ejecutar el evaluador.
- Bash, para ejecutar `evaluate.sh`.

## Compilar y ejecutar

```bash
cmake -S . -B build && cmake --build build

./build/fpga_place <sitemap> <nets> <pl_inicial> <pl_salida>
# ./build/fpga_place benchmarks/FPGA01/FPGA01.{sitemap,nets,pl} outputs/FPGA01/new_FPGA01.pl
```

## Evaluar

El `evaluator` es un binario Linux x86-64; se ejecuta con Docker en cualquier
sistema operativo.

1. Iniciar Docker.
2. Evaluar un placement:

```bash
./evaluate.sh <BENCHMARK> <placement_generado.pl>
```

> La primera ejecución construye la imagen en `docker/Dockerfile`.
