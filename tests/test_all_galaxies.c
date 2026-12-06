#include "dynamics.h"
#include "csv_reader.h"
#include <stdio.h>
#include <stdlib.h>

int	main(void)
{
	t_galaxy	*galaxies;
	size_t	count;
	size_t	i;
	double	q_in;
	double	q_out;

	galaxies = NULL;
	count = 0;

	if (load_galaxies("data/analysis_tables/galaxies.csv", &galaxies, &count) == -1)
	{
		fprintf(stderr, "failed to load galxies\n");
		return (1);
	}

	i = 0;
	while (i < count)
	{
    	q_in = toomre_q(&galaxies[i], galaxies[i].inner_radius);
    	q_out = toomre_q(&galaxies[i], galaxies[i].outer_radius);

    	printf("%-18s | Q_in = %.4f | Q_out = %.4f\n", galaxies[i].name, q_in, q_out);

    	i++;
	}

	printf("Loaded %zu galaxies\n", count);
	free(galaxies);
	return (0);
}