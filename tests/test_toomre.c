#include "galaxy.h"
#include "dynamics.h"
#include <stdio.h>

int	main(void)
{
	t_galaxy galaxy;
	double	q_in;
	double	q_out;

	galaxy = (t_galaxy){0};
	galaxy.bh_mass = 10.9e6;
	galaxy.disk_sigma_a = 7.3e6;
	galaxy.inner_radius = 0.190;
	galaxy.outer_radius = 0.770;
	galaxy.disk_sigma_a_error = 0.9e6;

	q_in = toomre_q(&galaxy, galaxy.inner_radius);
	q_out = toomre_q(&galaxy, galaxy.outer_radius);

	printf("Q_in = %.4f\n", q_in);
	printf("Q_out = %.4f\n", q_out);

	return (0);
}