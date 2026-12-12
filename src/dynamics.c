#include "dynamics.h"
#include "constants.h"
#include <math.h>
#include <stddef.h>

double	keplerian_velocity(const	t_galaxy *galaxy, double	radius)
{
	double	mass;

	if (galaxy == NULL)
		return (NAN);
	
	mass = galaxy->bh_mass;

	if (radius <= 0.0 || mass < 0.0)
		return (NAN);

	return (sqrt(G_ASTRO * mass / radius));
}

double	keplerian_angular_velocity(const	t_galaxy *galaxy, double radius)
{
	double	 velocity;

	velocity = keplerian_velocity(galaxy, radius);

	if (isnan(velocity))
		return (NAN);

	return (velocity / (radius * PC_TO_KM));
}

double	keplerian_period(const	t_galaxy *galaxy, double	radius)
{
	double	angular_velocity;

	angular_velocity = keplerian_angular_velocity(galaxy, radius);

	if (isnan(angular_velocity))
		return (NAN);

	return (2*PI / (angular_velocity * SECONDS_PER_YEAR));
}

double	schwarzschild_radius(const	t_galaxy *galaxy)
{
	double	mass;

	if	(galaxy == NULL)
		return (NAN);

	mass = galaxy->bh_mass;

	if	(mass <= 0.0)
		return (NAN);

	return ((2 * G_ASTRO * mass) / (SPEED_OF_LIGHT * SPEED_OF_LIGHT));
}

double	effective_disk_sigma_a(const	t_galaxy *galaxy)
{
	double	result;

	if (galaxy == NULL)
		return (NAN);
	result = galaxy->disk_sigma_a;
	if (result < 0.0)
	{
		if (galaxy->disk_sigma_a_error <= 0.0)
			return (NAN);
		result = 2.0 * galaxy->disk_sigma_a_error;
	}
	return (result);
}

double	mestel_surface_density(const	t_galaxy *galaxy, double	radius)
{
	double	disk_sigma_a;

	if (galaxy == NULL || radius <= 0.0)
		return (NAN);
	disk_sigma_a = effective_disk_sigma_a(galaxy);
	if (isnan(disk_sigma_a))
		return (NAN);
	return (disk_sigma_a / radius);
}

double	mestel_disk_velocity(const	t_galaxy *galaxy)
{
	double	disk_sigma_a;
	if (galaxy == NULL)
		return (NAN);
	disk_sigma_a = effective_disk_sigma_a(galaxy);
	if (isnan(disk_sigma_a))
		return (NAN);
	return (sqrt(2 * PI * G_ASTRO * disk_sigma_a));
}

double	combined_rotation_velocity(const	t_galaxy *galaxy, double	radius)
{
	double	v_disk;
	double	v_bh;

	if (galaxy == NULL || radius <= 0.0)
		return (NAN);
	v_bh = keplerian_velocity(galaxy, radius);
	v_disk = mestel_disk_velocity(galaxy);
	return (sqrt((v_bh * v_bh) + (v_disk * v_disk)));
}

double	epicyclic_frequency(const	t_galaxy *galaxy, double	radius)
{
	double	disk_sigma_a;
	double	r2;
	double 	r3;
	double	mass;
	double	epi_freq;

	if (galaxy == NULL || radius <= 0.0) 
		return (NAN);
	disk_sigma_a = effective_disk_sigma_a(galaxy);
	if (isnan(disk_sigma_a))
		return (NAN);
	r2 = radius * radius;
	r3 = r2 * radius;
	mass = galaxy->bh_mass;
	if (mass < 0.0)
		return (NAN);
	epi_freq = sqrt((G_ASTRO * mass / r3)
				 + (4.0 * PI * G_ASTRO * disk_sigma_a / r2));
	return (epi_freq / PC_TO_KM);
}

double	toomre_q(const	t_galaxy *galaxy, double	radius)
{
	double	kappa;
	double	sigma;
	// double	cs;

	// cs = PAPER_SOUND_SPEED * sqrt(galaxy->outer_radius / radius);

	if (galaxy == NULL || radius <= 0.0)
		return (NAN);
	kappa = epicyclic_frequency(galaxy, radius);
	sigma = mestel_surface_density(galaxy, radius);
	if (isnan(kappa) || isnan(sigma) || sigma <= 0.0)
		return (NAN);
	return ((kappa * PC_TO_KM * PAPER_SOUND_SPEED)
			/ (PI * G_ASTRO * sigma));
}

double	temperature_profile(double	r, double	r0, double	T0, double q)
{
	return T0 * pow(r / r0, -q);
}

double	sound_speed(double	temperature)
{
	return 0.08 * sqrt(temperature);
}

double	toomre_q_temperature(const t_galaxy *galaxy, double radius, double r0, double T0, double q)
{
    double  kappa;
    double  sigma;
    double  temperature;
    double  cs;

    if (galaxy == NULL || !isfinite(radius) || radius <= 0.0
        || !isfinite(r0) || r0 <= 0.0
        || !isfinite(T0) || T0 <= 0.0 || !isfinite(q))
        return (NAN);

    kappa = epicyclic_frequency(galaxy, radius);
    sigma = mestel_surface_density(galaxy, radius);
    temperature = temperature_profile(radius, r0, T0, q);
    cs = sound_speed(temperature);

    if (!isfinite(kappa) || !isfinite(sigma) || sigma <= 0.0
        || !isfinite(cs) || cs <= 0.0)
        return (NAN);

    return ((kappa * PC_TO_KM * cs)
            / (PI * G_ASTRO * sigma));
}