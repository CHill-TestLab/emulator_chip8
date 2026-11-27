FROM debian:bookworm AS builder

RUN apt-get update && apt-get install -y --no-install-recommends
    build-essential
    cmake
    ninja-build
