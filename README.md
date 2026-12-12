# Maser Disk Analysis

Computing project in C, for analyzing the physical properties and gravitaional stability
of H2O megamaser disks around smbhs.

## Features

- Disk surface density and mass
- Rotational velocity
- Angular velocity
- Orbital period
- Epicyclic frequency
- Toomre parameter
- Observational data processing/
- Visualization/plots

## NGC 4258 temperature profile

From the repository root, build the C program and regenerate the CSV:

```sh
make
./maser --temp-profile 38350000 720000 140000 0.1053 0.2977 976.5625 101 \
    > data/ngc4258_temperature_profile.csv
```

The first five values come from the NGC 4258 row in [galaxies.csv](data/analysis_tables/galaxies.csv). The arguments to `--temp-profile` are listed in order below.

| Argument | Value | Unit |
| --- | ---: | --- |
| Black hole mass | 38350000 | Solar masses |
| Mestel surface-density normalization | 720000 | Solar masses per parsec |
| Uncertainty in the normalization | 140000 | Solar masses per parsec |
| Inner disk radius | 0.1053 | Parsecs |
| Outer disk radius | 0.2977 | Parsecs |
| Reference temperature | 976.5625 | Kelvin |
| Radial sample count, including both endpoints | 101 | Samples |

The model uses the midpoint of the two radii as the reference radius and evaluates temperature exponents of 0, 0.5, and 1. The reference temperature gives a sound speed of 2.5 km/s, so the constant-temperature Toomre Q matches the paper baseline used by the code.

To install the plotting dependencies and display the temperature, sound-speed, and Toomre Q profiles:

```sh
python3 -m venv .venv
.venv/bin/python -m pip install numpy pandas matplotlib
.venv/bin/python python/plot_temperature_profile.py
```

## Tests and diagnostics

Run `make test` for automated physics checks. Run `make diagnostics` to print the Keplerian, Mestel, Toomre, and NGC 4258 results for manual inspection.

## Reference
Deepshika et al. (2026)
Analysis of H2O megamaser disks and supermassive black hole masses
DOI: 10.1093/pasj/psag122

