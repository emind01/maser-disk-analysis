import subprocess
from pathlib import Path

import matplotlib.pyplot as plt
import pandas as pd

project_folder = Path(__file__).resolve().parent.parent
maser_program = project_folder / "maser"

galaxies = pd.read_csv(project_folder / "data/analysis_tables/galaxies.csv")

for galaxy in galaxies.itertuples(index=False):
    galaxy_name = galaxy.name
    number_of_points = 100

    arguments = [
        str(maser_program),
        "--profile",
        str(galaxy.bh_mass),
        str(galaxy.disk_sigma_a),
        str(galaxy.disk_sigma_a_error),
        str(galaxy.inner_radius),
        str(galaxy.outer_radius),
        str(number_of_points),
    ]

    result = subprocess.run(arguments, capture_output=True, text=True, check=True,)

    lines = result.stdout.strip().split("\n")

    radius = []
    q_values = []

    for line in lines[1:]:
        values = line.split(",")
        radius.append(float(values[0]))
        q_values.append(float(values[1]))

    plt.figure()

    plt.plot(radius, q_values, label=galaxy_name)
    plt.axhline(1, color="red", linestyle="--", label="Q = 1")

    plt.xlabel("Radius (pc)")
    plt.ylabel("Toomre Q")
    plt.title(f"Toomre Q vs Radius - {galaxy_name}")
    plt.legend()
    plt.grid(True)

    figure_name = "toomre_" + galaxy_name.lower().replace(" ", "_") + ".png"

    plt.savefig(project_folder / "figures" / figure_name, dpi=300, bbox_inches="tight")

    #plt.show()
    plt.close()