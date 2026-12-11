from pathlib import Path
import subprocess
import pandas as pd

ROOT = Path(__file__).resolve().parent.parent
GALAXIES_CSV = ROOT / "data/analysis_tables/galaxies.csv"
MASER_EXECUTABLE = ROOT / "maser"

def	calculate_q(galaxy):
	arguments = [					#./maser 38350000 720000 140000 0.1053 0.2977
		str(MASER_EXECUTABLE),
		str(galaxy.bh_mass),
		str(galaxy.disk_sigma_a),
		str(galaxy.disk_sigma_a_error),
		str(galaxy.inner_radius),
		str(galaxy.outer_radius),
	]

	result = subprocess.run(
		arguments, capture_output=True, text=True, check=True, 	#"0.3255924152,0.1978836946\n"
	)			
								
	output = result.stdout.strip()  #"0.3255924152,0.1978836946"
	values = output.split(",")		#["0.3255924152", "0.1978836946"]

	q_in = float(values[0])
	q_out = float(values[1])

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