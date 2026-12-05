#include "galaxy.h"
#include "dynamics.h"
#include <stdio.h>

int	main(void)
{
	t_galaxy	galaxy;
	FILE		*file;
	int			n;
	int			j;
	double		step;
	double		r;
	double		velocity;

	galaxy = (t_galaxy){0};
	galaxy.bh_mass = 1.0e7;
	galaxy.inner_radius = 0.1;
	galaxy.outer_radius = 0.5;

	printf("Number of intervals: ");
	if (scanf("%d", &n) != 1 || n <= 0)
		return (1);

	step = (galaxy.outer_radius - galaxy.inner_radius) / n;
	file = fopen("data/keplerian.csv", "w");
	if (file == NULL)
	{
		perror("Failed to open CSV file");
		return (1);
	}

	fprintf(file, "radius_pc,velocity_km_s\n");
	j = 0;
	while (j <= n)
	{
		r = galaxy.inner_radius + j * step;
		velocity = keplerian_velocity(&galaxy, r);
		fprintf(file, "%.6f,%.6f\n", r, velocity);
		j++;
	}
	fclose(file);
	printf("Saved data/keplerian.csv\n");
	return (0);
}
