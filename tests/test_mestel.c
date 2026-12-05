#include "galaxy.h"
#include "dynamics.h"
#include <stdio.h>

int	main(void)
{
	t_galaxy	galaxy;

	galaxy = (t_galaxy){0};
	galaxy.bh_mass = 1.0e7;
	galaxy.inner_radius = 0.1;
	galaxy.outer_radius = 0.5;
	galaxy.disk_sigma_a = 1.0e6;
	galaxy.disk_sigma_a_error = 1.0e5;

	printf("=== MESTEL DISK ===\n\n");

	printf("Test 1: Positive normalization\n");
	printf("Effective K = %.6e M_sun/pc\n",
		effective_disk_sigma_a(&galaxy));

	printf("Sigma(0.1 pc) = %.6e M_sun/pc^2\n",
		mestel_surface_density(&galaxy, 0.1));
	printf("Sigma(0.2 pc) = %.6e M_sun/pc^2\n",
		mestel_surface_density(&galaxy, 0.2));
	printf("Sigma(0.5 pc) = %.6e M_sun/pc^2\n",
		mestel_surface_density(&galaxy, 0.5));

	printf("\nDisk velocity = %.2f km/s\n",
		mestel_disk_velocity(&galaxy));

	printf("Combined velocity (0.1 pc) = %.2f km/s\n",
		combined_rotation_velocity(&galaxy, 0.1));
	printf("Combined velocity (0.5 pc) = %.2f km/s\n",
		combined_rotation_velocity(&galaxy, 0.5));

	printf("\nTest 2: Negative fitted normalization\n");
	galaxy.disk_sigma_a = -1.0e6;

	printf("Original K = %.6e M_sun/pc\n",
		galaxy.disk_sigma_a);
	printf("Corrected K = %.6e M_sun/pc\n",
		effective_disk_sigma_a(&galaxy));

	printf("Corrected Sigma(0.2 pc) = %.6e M_sun/pc^2\n",
		mestel_surface_density(&galaxy, 0.2));

	printf("Corrected disk velocity = %.2f km/s\n",
		mestel_disk_velocity(&galaxy));

	return (0);
}
