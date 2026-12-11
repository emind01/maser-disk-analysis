from pathlib import Path
import pandas as pd

from analysis import calculate_q


ROOT = Path(__file__).resolve().parent.parent
GALAXIES_CSV = ROOT / "data/analysis_tables/galaxies.csv"
REFERENCE_CSV = ROOT / "data/analysis_tables/toomre_reference.csv"

def compare_q(calculated_q, reference_text):
    if reference_text.startswith("<"):
        limit = float(reference_text.removeprefix("<"))

        if calculated_q < limit:
            return "PASS"
        else:
            return "FAIL"

    else:

        reference_q = float(reference_text)

        difference = abs(calculated_q - reference_q)
        percentage = difference / abs(reference_q) * 100

        return f"{percentage:.3f}%"

def main():

    galaxies = pd.read_csv(GALAXIES_CSV)
    references = pd.read_csv(REFERENCE_CSV, dtype={"q_in_cs": str, "q_out_cs": str})

    reference_data = {}

    for reference in references.itertuples(index=False):
        reference_data[reference.name] = reference

    for galaxy in galaxies.itertuples(index=False):

        q_in, q_out = calculate_q(galaxy)

        reference = reference_data[galaxy.name]

        in_result = compare_q(q_in, reference.q_in_cs)
        out_result = compare_q(q_out, reference.q_out_cs)

        print(
            f"{galaxy.name:<18} | "
            f"In: {in_result} | "
            f"Out: {out_result}"
        )

if __name__ == "__main__":
    main()
