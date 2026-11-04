# Entorno Linux x86-64 para ejecutar el evaluador
FROM --platform=linux/amd64 ubuntu:22.04

RUN apt-get update \
    && apt-get install -y --no-install-recommends libstdc++6 ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /work
CMD ["bash"]
