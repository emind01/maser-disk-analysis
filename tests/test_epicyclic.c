#include "galaxy.h"
#include "dynamics.h"
#include "constants.h"
#include <stdio.h>
#include <math.h>

int	main(void)
{
	t_galaxy	galaxy;
	double	r;
	double	kappa;
	double	omega;
	double	ratio;
	int		failed;

	galaxy = (t_galaxy){0};
	galaxy.bh_mass = 1.0e7;
	galaxy.disk_sigma_a = 1.0e6;
	galaxy.disk_sigma_a_error = 1.0e5;
	galaxy.inner_radius = 0.1;
	galaxy.outer_radius = 0.5;
	r = 0.2;
	failed = 0;

	printf("=== EPICYCLIC FREQUENCY ===\n\n");

	/* Test 1: Black hole only */
	galaxy.disk_sigma_a = 0.0;
	kappa = epicyclic_frequency(&galaxy, r);
	omega = keplerian_angular_velocity(&galaxy, r);
	ratio = kappa / omega;

	printf("TEST 1: Black hole only\n");
	printf("Kappa = %.6e 1/s\n", kappa);
	printf("Omega = %.6e 1/s\n", omega);
	printf("Kappa / Omega = %.6f (expected 1.0)\n", ratio);
	if (isfinite(ratio) && fabs(ratio - 1.0) < 1e-6)
		printf("PASS\n\n");
	else
	{
		printf("FAIL\n\n");
		failed = 1;
	}

	/* Test 2: Mestel disk only */
	galaxy.bh_mass = 0.0;
	galaxy.disk_sigma_a = 1.0e6;
	kappa = epicyclic_frequency(&galaxy, r);
	omega = mestel_disk_velocity(&galaxy) / (r * PC_TO_KM);
	ratio = kappa / omega;

	printf("TEST 2: Mestel disk only\n");
	printf("Kappa = %.6e 1/s\n", kappa);
	printf("Omega = %.6e 1/s\n", omega);
	printf("Kappa / Omega = %.6f (expected %.6f)\n",
		ratio, sqrt(2.0));
	if (isfinite(ratio) && fabs(ratio - sqrt(2.0)) < 1e-6)
		printf("PASS\n\n");
	else
	{
		printf("FAIL\n\n");
		failed = 1;
	}

	/* Test 3: Combined gravity */
	galaxy.bh_mass = 1.0e7;
	galaxy.disk_sigma_a = 1.0e6;
	kappa = epicyclic_frequency(&galaxy, r);
	omega = combined_rotation_velocity(&galaxy, r)
		/ (r * PC_TO_KM);
	ratio = kappa / omega;

	printf("TEST 3: Combined gravity\n");
	printf("Kappa = %.6e 1/s\n", kappa);
	printf("Omega = %.6e 1/s\n", omega);
	printf("Kappa / Omega = %.6f\n", ratio);

	if (isfinite(ratio) && ratio > 1.0 && ratio < sqrt(2.0))
		printf("PASS\n");
	else
	{
		printf("FAIL\n");
		failed = 1;
	}

	return (failed);
}
