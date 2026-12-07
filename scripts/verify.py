"""Сравнение 1/4 MPI-процессов и независимого расчёта NumPy."""
import argparse
import os
from pathlib import Path
import subprocess
import tempfile
import numpy as np
from PIL import Image

parser = argparse.ArgumentParser()
parser.add_argument('--binary', default='./build/blur_mpi')
parser.add_argument('--container', action='store_true')
args = parser.parse_args()
root = Path(__file__).resolve().parents[1]
binary = Path(args.binary).resolve()
base = ['mpirun', '--oversubscribe']
if args.container:
    os.environ.update(UCX_VFS_ENABLE='n', HWLOC_COMPONENTS='-linux')
    base += ['--bind-to', 'none', '--mca', 'pml', 'ob1', '--mca', 'btl', 'self,sm']

def read(path):
    return np.asarray(Image.open(path)).astype(int)

with tempfile.TemporaryDirectory() as temp:
    outs = []
    for processes in [1, 4]:
        output = Path(temp) / f'p{processes}.ppm'
        subprocess.run(base + ['-np', str(processes), str(binary),
                       str(root / 'data/original.ppm'), str(output), '0.08'], check=True)
        outs.append(read(output))
    original = read(root / 'data/original.ppm')
    h, w, _ = original.shape
    radius = np.hypot(np.fft.fftfreq(h)[:, None], np.fft.fftfreq(w)[None, :])
    expected = np.stack([
        np.fft.ifft2(np.fft.fft2(original[:, :, c]) * (radius <= .08)).real
        for c in range(3)], axis=2)
    expected = np.clip(np.floor(expected + .5), 0, 255).astype(int)
    parallel_error = int(np.abs(outs[0] - outs[1]).max())
    reference_error = int(np.abs(outs[0] - expected).max())
    print(f'P1 vs P4: max channel difference = {parallel_error}')
    print(f'NumPy reference: max channel difference = {reference_error}')
    if parallel_error > 1 or reference_error > 1:
        raise SystemExit('Verification failed')
    print('PASS')
