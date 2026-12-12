from pathlib import Path

import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

# Load the C-generated results
ROOT = Path(__file__).resolve().parent.parent
df = pd.read_csv(ROOT / "data/ngc4258_temperature_profile.csv")

r = df["radius_pc"]

models = [
    (0.0, "q0"),
    (0.5, "q05"),
    (1.0, "q1"),
]

# Check baseline consistency
assert np.allclose(df["Q_paper"], df["Q_q0"], rtol=1e-8)
assert np.allclose(df["T_q0_K"], 976.5625)

print("CSV validation passed!")

# Plot 1: Temperature
plt.figure()

for q, suffix in models:
    plt.plot(r, df[f"T_{suffix}_K"], label=f"q = {q:g}")

plt.xlabel("Radius (pc)")
plt.ylabel("Temperature (K)")
plt.title("NGC 4258 - Radial Temperature Profile")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.show()

# Plot 2: Sound speed
plt.figure()

for q, suffix in models:
    plt.plot(r, df[f"cs_{suffix}_km_s"], label=f"q = {q:g}")

plt.xlabel("Radius (pc)")
plt.ylabel("Sound speed (km/s)")
plt.title("NGC 4258 - Radial Sound Speed")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.show()

# Plot 3: Toomre Q
plt.figure()

for q, suffix in models:
    plt.plot(r, df[f"Q_{suffix}"], label=f"q = {q:g}")

plt.axhline(1.0, color="black", linestyle="--", label="Q = 1")

plt.xlabel("Radius (pc)")
plt.ylabel("Toomre Q")
plt.title("NGC 4258 - Temperature Sensitivity of Toomre Q")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.show()
