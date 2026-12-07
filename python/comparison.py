from pathlib import Path
import pandas as pd

from analysis import calculate_q

ROOT = 	Path(__file__).resolve().parent.parent
GALAXIES_CSV = ROOT / "data/analysis_tables/galaxies.csv"
REFERENCE_CSV = ROOT / "data/analysis_tables/toomre_reference.csv"

def main():
	galaxies = pd.read_csv(GALAXIES_CSV)
	references = pd.read_csv(REFERENCE_CSV, dtype={"q_in_cs": str, "q_out_cs": str})

	for column in ["q_in_cs", "q_out_cs"]:
		references[column + "_upper"] = (
			references[column].str.startswith("<")
		)

		references[column] = pd.to_numeric(
			references[column].str.removeprefix("<")
		)

	results = []

	for galaxy in galaxies.itertuples(index=False):
		q_in, q_out = calculate_q(galaxy)

		results.append({
			"name" : galaxy.name,
			"q_in_calc" : q_in,
			"q_out_calc" : q_out,
		})

	calculated = pd.DataFrame(results)

	comparison = calculated.merge(
		references,
		on="name",
		how="inner",
		validate="one_to_one",
	)

	if len(comparison) != len(galaxies) or len(comparison) != len(references):
		raise ValueError("missing galxies from the comparison")

	for side in ["in", "out"]:
		calculated_q = comparison[f"q_{side}_calc"]
		reference_q = comparison[f"q_{side}_cs"]
		upper_limit = comparison[f"q_{side}_cs_upper"]

		comparison[f"{side}_error_pct"] = (
			(calculated_q - reference_q).abs()
			/ reference_q.abs() * 100 
		).where(~upper_limit)

		comparison[f"{side}_within_limit"] = (
			calculated_q < reference_q
		).where(upper_limit)

	for row in comparison.itertuples(index=False):
		if row.q_in_cs_upper or row.q_out_cs_upper:
			print(
				f"{row.name:<18} | Upper limits: "
				f"{'PASS' if row.in_within_limit else 'FAIL'} | "
				f"{'PASS' if row.out_within_limit else 'FAIL'}" 
			)

		else:
			print(
				f"{row.name:<18} | "
				f"In: {row.in_error_pct:7.3f}% | "
				f"Out: {row.out_error_pct:7.3f}%" 
			)

if __name__ == "__main__":
	main()