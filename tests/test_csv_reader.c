
#include "csv_reader.h"
#include <stdio.h>
#include <stdlib.h>

int	main(void)
{
	t_galaxy	*galaxies;
	size_t		count;
	size_t		i;

	galaxies = NULL;
	count = 0;

	if (load_galaxies("data/analysis_tables/galaxies.csv",
			&galaxies, &count) == -1)
	{
		fprintf(stderr, "Failed to load galaxies\n");
		return (1);
	}

	printf("Successfully loaded %zu galaxies\n\n", count);

	i = 0;
	while (i < count)
	{
		printf("[%zu] %s\n", i + 1, galaxies[i].name);
		printf("  BH mass:            %.2f M_sun\n",
			galaxies[i].bh_mass);
		printf("  Disk normalization: %.2f M_sun/pc\n",
			galaxies[i].disk_sigma_a);
		printf("  Normalization error: %.2f M_sun/pc\n",
			galaxies[i].disk_sigma_a_error);
		printf("  Inner radius:       %.4f pc\n",
			galaxies[i].inner_radius);
		printf("  Outer radius:       %.4f pc\n\n",
			galaxies[i].outer_radius);
		i++;
	}

	free(galaxies);
	return (0);
}
