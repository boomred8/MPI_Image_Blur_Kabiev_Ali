#!/usr/bin/env bash
# Только для исходного Linux-контейнера с Open MPI 5 без dev-заголовков.
set -euo pipefail
cd "$(dirname "$0")/../.."
mkdir -p build results
g++ -O3 -std=c++17 -Wall -Wextra -pedantic -Iinclude -Itools/container src/*.cpp /usr/lib/x86_64-linux-gnu/libmpi.so.40 -o build/blur_mpi
export UCX_VFS_ENABLE=n HWLOC_COMPONENTS=-linux
mpirun --oversubscribe --bind-to none --mca pml ob1 --mca btl self,sm -np 4 ./build/blur_mpi data/original.ppm results/container_result.ppm 0.08
