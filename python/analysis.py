from pathlib import Path
import subprocess
import pandas as pd

ROOT = Path(__file__).resolve().parent.parent
GALAXIES_CSV = ROOT / "data/analysis_tables/galaxies.csv"
MASER_EXECUTABLE = ROOT / "maser"

def	calculate_q(galaxy):
	arguments = [
		str(MASER_EXECUTABLE),
		str(galaxy.bh_mass),
		str(galaxy.disk_sigma_a),
		str(galaxy.disk_sigma_a_error),
		str(galaxy.inner_radius),
		str(galaxy.outer_radius),
	]

	result = subprocess.run(
		arguments,
		capture_output=True,
		text=True,
		check=True,
	)

	q_in, q_out = map(float, result.stdout.strip().split(","))
	return q_in, q_out

def	main():
	galaxies = pd.read_csv(GALAXIES_CSV)

	results = []

	for galaxy in galaxies.itertuples(index=False):
		q_in, q_out = calculate_q(galaxy)

		results.append({
			"name": galaxy.name,
			"q_in_calc": q_in,
			"q_out_calc": q_out,
		})

	results_df = pd.DataFrame(results)
	print(results_df.to_string(index=False))
	
if __name__ == "__main__":
	main()