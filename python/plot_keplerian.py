from pathlib import Path

import numpy as np
import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parent.parent
csv_path = ROOT / "data/keplerian.csv"
if not csv_path.is_file():
    raise SystemExit(f"Missing Keplerian rotation data at {csv_path}.")

data = np.loadtxt(
	csv_path,
	delimiter=",",
	skiprows=1
)

radius = data[:,0]
velocity = data[:,1]

plt.plot(radius, velocity, marker="o", markersize=5, label="Keplerian rotation")

plt.xlabel("Radius (pc)")
plt.ylabel("Velocity (km/s)")
plt.title("Keplerian Rotation Curve")

plt.legend()
plt.grid(True)
plt.savefig(ROOT / "figures/keplerian.png", dpi=300, bbox_inches="tight")
plt.show()

