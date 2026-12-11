#include "galaxy.h"
#include "dynamics.h"
#include <stdio.h>
#include <math.h>

int main(void)
{
    t_galaxy galaxy;

    double kappa_in;
    double kappa_out;
    double sigma_in;
    double sigma_out;

    galaxy.bh_mass = 38.35e6;
    galaxy.disk_sigma_a = 0.72e6;
    galaxy.disk_sigma_a_error = 0.14e6;
    galaxy.inner_radius = 0.1053;
    galaxy.outer_radius = 0.2977;

    kappa_in = epicyclic_frequency(&galaxy, galaxy.inner_radius);
    kappa_out = epicyclic_frequency(&galaxy, galaxy.outer_radius);

    sigma_in = mestel_surface_density(&galaxy, galaxy.inner_radius);
    sigma_out = mestel_surface_density(&galaxy, galaxy.outer_radius);

    printf("kappa_in: %.6e 1/s\n", kappa_in);
    printf("kappa_out: %.6e 1/s\n", kappa_out);

    printf("sigma_in: %.6e Msun/pc^2\n", sigma_in);
    printf("sigma_out: %.6e Msun/pc^2\n\n", sigma_out);

	// table 7 and 5 values 
	printf("kappa_in: %.3f%%\n", fabs(kappa_in - 39e-11) / 39e-11 * 100);
	printf("kappa_out: %.3f%%\n", fabs(kappa_out - 8.3e-11) / 8.3e-11 * 100);
	printf("sigma_in: %.3f%%\n", fabs(sigma_in - 6.9e6) / 6.9e6 * 100);
	printf("sigma_out: %.3f%%\n", fabs(sigma_out - 2.4e6) / 2.4e6 * 100);

    return (0);
}
