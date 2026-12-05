#include "galaxy.h"
#include "dynamics.h"
#include <stdio.h>

int	main(void)
{
	t_galaxy	galaxy;
	double	rs;

	galaxy = (t_galaxy){0};
	galaxy.bh_mass = 1.0e7;
	galaxy.inner_radius = 0.1;
	galaxy.outer_radius = 0.5;

	printf("=== KEPLERIAN DYNAMICS ===\n\n");

	printf("V_in = %.2f km/s\n",
		keplerian_velocity(&galaxy, galaxy.inner_radius));
	printf("V_out = %.2f km/s\n",
		keplerian_velocity(&galaxy, galaxy.outer_radius));

	printf("\nOmega_in = %.6e 1/s\n",
		keplerian_angular_velocity(&galaxy, galaxy.inner_radius));
	printf("Omega_out = %.6e 1/s\n",
		keplerian_angular_velocity(&galaxy, galaxy.outer_radius));

	printf("\nT_in = %.2f years\n",
		keplerian_period(&galaxy, galaxy.inner_radius));
	printf("T_out = %.2f years\n",
		keplerian_period(&galaxy, galaxy.outer_radius));

	rs = schwarzschild_radius(&galaxy);
	printf("\nSchwarzschild radius = %.6e pc\n", rs);
	printf("Inner radius / Rs = %.2e\n",
		galaxy.inner_radius / rs);
	printf("Outer radius / Rs = %.2e\n",
		galaxy.outer_radius / rs);

	return (0);
}
