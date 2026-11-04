#!/usr/bin/env bash
# Ejecuta el evaluator dentro de Docker
# Uso: ./evaluate.sh <BENCHMARK> <ruta_pl_generado>
set -euo pipefail

IMAGE=ie0411-evaluator
cd "$(dirname "$0")"

if [ $# -ne 2 ]; then
  echo "Uso: $0 <BENCHMARK> <ruta_pl_generado>" >&2
  exit 1
fi
BM=$1
OUT=$2

if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
  docker build --platform linux/amd64 -t "$IMAGE" docker
fi

docker run --rm --platform linux/amd64 -v "$PWD":/work "$IMAGE" \
  ./benchmarks/evaluator \
  "benchmarks/$BM/$BM.sitemap" \
  "benchmarks/$BM/$BM.nets" \
  "benchmarks/$BM/$BM.pl" \
  "$OUT"
