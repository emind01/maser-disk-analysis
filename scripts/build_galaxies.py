"""Join the published mass and radius tables using the units in galaxy.h."""

import csv
import re
from decimal import Decimal
from pathlib import Path

DATA_DIR = Path(__file__).resolve().parents[1] / "data"
RAW_DIR = DATA_DIR / "raw_tables"
OUTPUT = DATA_DIR / "analysis_tables" / "galaxies.csv"
HEADER = (
    "name", "bh_mass", "disk_sigma_a", "disk_sigma_a_error",
    "inner_radius", "outer_radius",
)
NAME_FOOTNOTE = re.compile(r" (?:dagger|double_dagger|section|double_bar)$")
MILLION = Decimal("1e6")


def read_table(filename):
    with (RAW_DIR / filename).open(encoding="ascii", newline="") as source:
        reader = csv.reader(source, skipinitialspace=True)
        labels = [label.strip(" -") for label in next(reader)]
        units = [unit.strip() for unit in next(reader)]
        columns = list(zip(labels, units, strict=True))
        next(reader)  # The third header row contains column numbers.
        galaxies = {}
        for row in reader:
            name = NAME_FOOTNOTE.sub("", row[0].strip())
            if not name:
                # Table 2 has alternate fits without disk measurements.
                continue
            if name in galaxies:
                raise ValueError(f"{filename}: duplicate galaxy {name}")
            galaxies[name] = dict(zip(columns, (v.strip() for v in row), strict=True))
    return galaxies


def measurement(cell):
    value, error = cell.split("+/-")
    return Decimal(value.strip()), Decimal(error.strip())


def galaxy_rows(masses, radii):
    if masses.keys() != radii.keys():
        only_masses = sorted(masses.keys() - radii.keys())
        only_radii = sorted(radii.keys() - masses.keys())
        raise ValueError(f"Unmatched galaxies: Table 2 {only_masses}, Table 4 {only_radii}")
    for name, mass_row in masses.items():
        mass, _ = measurement(mass_row["M_BH", "(10^6 msun)"])
        sigma_a, sigma_error = measurement(mass_row["sigma_outa_out", "(10^6 msun pc^-1)"])
        inner_radius, _ = measurement(radii[name]["r_in", "(pc)"])
        outer_radius, _ = measurement(radii[name]["r_out", "(pc)"])
        yield (
            name,
            format(mass * MILLION, "f"),
            format(sigma_a * MILLION, "f"),
            format(sigma_error * MILLION, "f"),
            format(inner_radius, "f"),
            format(outer_radius, "f"),
        )


def main():
    masses = read_table("table_2.csv")
    radii = read_table("table_4.csv")
    rows = list(galaxy_rows(masses, radii))
    OUTPUT.parent.mkdir(parents=True, exist_ok=True)
    with OUTPUT.open("w", encoding="ascii", newline="") as destination:
        writer = csv.writer(destination)
        writer.writerow(HEADER)
        writer.writerows(rows)
    print(f"Wrote {len(rows)} galaxies to {OUTPUT.relative_to(DATA_DIR.parent)}")


if __name__ == "__main__":
    main()
