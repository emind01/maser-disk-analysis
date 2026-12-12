#ifndef DYNAMICS_H
# define DYNAMICS_H

#include "galaxy.h"

double	keplerian_velocity(const	t_galaxy *galaxy, double	radius);
double	keplerian_angular_velocity(const	t_galaxy *galaxy, double radius);
double	keplerian_period(const	t_galaxy *galaxy, double	radius);
double	schwarzschild_radius(const	t_galaxy *galaxy);
double	effective_disk_sigma_a(const	t_galaxy *galaxy);
double	mestel_surface_density(const	t_galaxy *galaxy, double	radius);
double	mestel_disk_velocity(const	t_galaxy *galaxy);
double	combined_rotation_velocity(const	t_galaxy *galaxy, double	radius);
double	epicyclic_frequency(const	t_galaxy *galaxy, double	radius);
double	toomre_q(const	t_galaxy *galaxy, double	radius);
double	temperature_profile(double	r, double	r0, double	T0, double q);
double	sound_speed(double	temperature);
double  toomre_q_temperature(const t_galaxy *galaxy, double radius, double r0, double T0, double q);

#endif