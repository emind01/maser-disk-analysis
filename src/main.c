#include "galaxy.h"
#include "dynamics.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <math.h>
#include <string.h>

#define ENDPOINTS 0
#define PROFILE 1
#define TEMPERATURE_PROFILE 2

static int parse_argument(char *str, double *value)
{
    char    *end;
    double  number;

    errno = 0;
    number = strtod(str, &end);
    if (end == str || *end != '\0' || errno == ERANGE
        || !isfinite(number))
        return (-1);
    *value = number;
    return (0);
}

static int parse_count(char *str)
{
    char    *end;
    long    count;

    errno = 0;
    count = strtol(str, &end, 10);
    if (errno == ERANGE || end == str || *end != '\0'
        || count < 2 || count > 100000)
        return (-1);
    return ((int)count);
}

static void print_endpoints(const t_galaxy *galaxy)
{
    double q_in = toomre_q(galaxy, galaxy->inner_radius);
    double q_out = toomre_q(galaxy, galaxy->outer_radius);

    printf("%.10g,%.10g\n", q_in, q_out);
}

static double sample_radius(const t_galaxy *galaxy, int i, int n)
{
    return (galaxy->inner_radius
        + i * (galaxy->outer_radius - galaxy->inner_radius) / (n - 1));
}

static void print_profile(const t_galaxy *galaxy, int n)
{
    int i;
    double radius;

    printf("radius_pc,Q\n");
    for (i = 0; i < n; i++)
    {
        radius = sample_radius(galaxy, i, n);
        printf("%.10g,%.10g\n", radius, toomre_q(galaxy, radius));
    }
}

static void print_temperature_profile(const t_galaxy *galaxy, int n, double T0)
{
    int i;
    int j;
    double radius;
    double r0 = (galaxy->inner_radius + galaxy->outer_radius) / 2.0;
    double temperature[3];
    double cs[3];
    double Q[3];
    const double exponents[3] = {0.0, 0.5, 1.0};

    printf("radius_pc,T_q0_K,T_q05_K,T_q1_K,"
        "cs_q0_km_s,cs_q05_km_s,cs_q1_km_s,Q_paper,Q_q0,Q_q05,Q_q1\n");

    for (i = 0; i < n; i++)
    {
        radius = sample_radius(galaxy, i, n);
        for (j = 0; j < 3; j++)
        {
            temperature[j] = temperature_profile(radius, r0, T0, exponents[j]);
            cs[j] = sound_speed(temperature[j]);
            Q[j] = toomre_q_temperature(galaxy, radius, r0, T0, exponents[j]);
        }

        printf("%.10g,%.10g,%.10g,%.10g,",
            radius, temperature[0], temperature[1], temperature[2]);
        printf("%.10g,%.10g,%.10g,", cs[0], cs[1], cs[2]);
        printf("%.10g,%.10g,%.10g,%.10g\n",
            toomre_q(galaxy, radius), Q[0], Q[1], Q[2]);
    }
}

int main(int argc, char **argv)
{
    t_galaxy    galaxy;
    int         mode = ENDPOINTS;
    int         offset;
    int         n;
    double      T0 = 0.0;

    if (argc == 8 && strcmp(argv[1], "--profile") == 0)
        mode = PROFILE;
    else if (argc == 9
        && strcmp(argv[1], "--temp-profile") == 0)
        mode = TEMPERATURE_PROFILE;
    else if (argc != 6)
    {
        fprintf(stderr, "invalid arguments\n");
        return (1);
    }

    offset = (mode != ENDPOINTS);

    if (parse_argument(argv[1 + offset], &galaxy.bh_mass) == -1
        || parse_argument(argv[2 + offset], &galaxy.disk_sigma_a) == -1
        || parse_argument(argv[3 + offset],
            &galaxy.disk_sigma_a_error) == -1
        || parse_argument(argv[4 + offset],
            &galaxy.inner_radius) == -1
        || parse_argument(argv[5 + offset],
            &galaxy.outer_radius) == -1)
    {
        fprintf(stderr, "invalid numerical argument\n");
        return (1);
    }

    if (galaxy.bh_mass <= 0 || galaxy.disk_sigma_a_error < 0
        || galaxy.inner_radius <= 0
        || galaxy.outer_radius <= galaxy.inner_radius)
    {
        fprintf(stderr, "check physical parameters\n");
        return (1);
    }

    if (mode == TEMPERATURE_PROFILE)
    {
        if (parse_argument(argv[7], &T0) == -1 || T0 <= 0)
        {
            fprintf(stderr, "invalid reference temperature\n");
            return (1);
        }
    }

    if (mode != ENDPOINTS)
    {
        n = parse_count(argv[argc - 1]);
        if (n == -1)
        {
            fprintf(stderr, "try between 2 and 100000\n");
            return (1);
        }

        if (mode == PROFILE)
            print_profile(&galaxy, n);
        else
            print_temperature_profile(&galaxy, n, T0);
    }
    else
        print_endpoints(&galaxy);

    return (0);
}
