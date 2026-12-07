#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p results
for cutoff in 0.20 0.08; do
  mpirun --oversubscribe -np 4 ./build/blur_mpi data/original.ppm "results/demo_${cutoff}.ppm" "$cutoff"
done
