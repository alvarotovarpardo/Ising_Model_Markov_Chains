import numpy as np
from pathlib import Path

d = Path("output")
for L in [10, 20, 30, 40, 50]:
    e = np.loadtxt(d / f"Energia_L{L}.dat", comments="#")
    m = np.loadtxt(d / f"Magneti_L{L}.dat", comments="#")
    i, j = np.argmax(e[:, 3]), np.argmax(m[:, 3])
    print(f"${L}\\times{L}$ & {e[i,3]:.2f} & {e[i,0]:.2f} & {m[j,3]:.1f} & {m[j,0]:.2f} \\\\")