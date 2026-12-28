FROM ubuntu:24.04

RUN apt update && apt install -y \
    gcc clang nasm binutils make gdb python3 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /work
COPY . .

RUN make clean && make
