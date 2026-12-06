#include "reference.h"
#include "csv_reader.h"
#include "dynamics.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main(void)
{
    t_toomre_reference  *references;
    size_t              count;
    size_t              i;
	size_t 				j;
	t_galaxy    		*galaxies;
	size_t      		galaxy_count;
	double q_in;
	double q_out;
	double error_in;
	double error_out;

    references = NULL;
    count = 0;
	galaxies = NULL;
	galaxy_count = 0;

    if (load_references("data/analysis_tables/toomre_reference.csv",
                        &references, &count) == -1)
    {
        fprintf(stderr, "Failed to load references\n");
        return (1);
    }

    printf("Successfully loaded %zu reference records\n\n", count);

	if (load_galaxies("data/analysis_tables/galaxies.csv", &galaxies, &galaxy_count) == -1)
	{
    	fprintf(stderr, "Failed to load galaxies\n");
    	free(references);
    	return (1);
	}

	i = 0;
	while (i < galaxy_count)
	{
    	j = 0;
    	while (j < count)
   		{
        	if (strcmp(galaxies[i].name, references[j].name) == 0)
            	break;
        	j++;
    	}

    	if (j == count)
    	{
        	printf("No reference found for %s\n", galaxies[i].name);
        	i++;
        	continue;
    	}

    	q_in = toomre_q(&galaxies[i], galaxies[i].inner_radius);
		q_out = toomre_q(&galaxies[i], galaxies[i].outer_radius);

		if (references[j].is_upper_limit)
		{
			printf("%-18s | Upper limits: %s | %s\n",
				galaxies[i].name,
				q_in < references[j].q_in_cs ? "PASS" : "FAIL",
				q_out < references[j].q_out_cs ? "PASS" : "FAIL");
		}
		else
		{
			error_in = fabs(q_in - references[j].q_in_cs)
				/ fabs(references[j].q_in_cs) * 100.0;

			error_out = fabs(q_out - references[j].q_out_cs)
				/ fabs(references[j].q_out_cs) * 100.0;

			printf("%-18s | In: %7.3f%% | Out: %7.3f%%\n",
				galaxies[i].name, error_in, error_out);
		}
    	i++;
	}

    free(references);
	free(galaxies);
    return (0);
}
