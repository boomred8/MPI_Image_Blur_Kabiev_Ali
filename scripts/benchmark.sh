#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p results
: > results/benchmark.log
for repeat in 1 2 3; do
  for p in 1 2 4; do
    mpirun --oversubscribe -np "$p" ./build/blur_mpi data/original.ppm "results/bench_p${p}.ppm" 0.08 | tee -a results/benchmark.log
  done
done
