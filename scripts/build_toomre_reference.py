"""Extract Table 7 reference values, with epicyclic frequencies in s^-1."""

import csv
from decimal import Decimal

from build_galaxies import DATA_DIR, read_table

OUTPUT = DATA_DIR / "analysis_tables" / "toomre_reference.csv"
HEADER = (
    "name", "sigma_v", "kappa_in", "kappa_out", "q_in_cs", "q_out_cs",
    "q_in_sigma_v", "q_out_sigma_v",
)
KAPPA_UNIT = "(10^-11s^-1)"


def reference_value(cell, scale=None):
    # Keep the inequality on an upper limit while extracting its threshold.
    value = cell.split("+/-", 1)[0].strip()
    limit = "<" if value.startswith("<") else ""
    number = Decimal(value.removeprefix("<"))
    if scale is not None:
        return limit + format(number * scale, "e")
    return limit + format(number, "f")


def main():
    table = read_table("table_7.csv")
    rows = []
    for name, values in table.items():
        # Match the spelling used by Tables 2 and 4 and galaxies.csv.
        if name == "ESO558-G009":
            name = "ESO 558-G009"
        rows.append((
            name,
            reference_value(values["sigma_v", "(km s^-1)"]),
            reference_value(values["kappa(r_in)", KAPPA_UNIT], Decimal("1e-11")),
            reference_value(values["kappa(r_out)", KAPPA_UNIT], Decimal("1e-11")),
            reference_value(values["Q(r_in, c_s)", ""]),
            reference_value(values["Q(r_out, c_s)", ""]),
            reference_value(values["Q(r_in, sigma_v)", ""]),
            reference_value(values["Q(r_out, sigma_v)", ""]),
        ))

    OUTPUT.parent.mkdir(parents=True, exist_ok=True)
    with OUTPUT.open("w", encoding="ascii", newline="") as destination:
        writer = csv.writer(destination)
        writer.writerow(HEADER)
        writer.writerows(rows)
    print(f"Wrote {len(rows)} galaxies to {OUTPUT.relative_to(DATA_DIR.parent)}")


if __name__ == "__main__":
    main()
