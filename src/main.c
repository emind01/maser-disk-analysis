#include "galaxy.h"
#include "dynamics.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <math.h>
#include <string.h>

static  int parse_argument(char *str, double *value)
{
    char    *end;
    double  number;

    errno = 0;
    number = strtod(str, &end);

    if (end == str || *end != '\0' || errno == ERANGE)
        return (-1);

    *value = number;
    return (0);
}

int main(int argc, char **argv)
{
    t_galaxy    galaxy;
    double  q_in;
    double  q_out;
    int profile;
    int offset;
    int n;
    int i;
    double  radius;
    double  q;

    profile = 0;

    if (argc == 8 && strcmp(argv[1], "--profile") == 0)
        profile = 1;
    else if (argc != 6)
    {
        fprintf(stderr, "invalid arguments\n");
        return (1);
    }

    offset = profile;

    if (parse_argument(argv[1 + offset], &galaxy.bh_mass) == -1
        || parse_argument(argv[2 + offset], &galaxy.disk_sigma_a) == -1
        || parse_argument(argv[3 + offset], &galaxy.disk_sigma_a_error) == -1
        || parse_argument(argv[4 + offset], &galaxy.inner_radius) == -1
        || parse_argument(argv[5 + offset], &galaxy.outer_radius) == -1)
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

    if (profile)
    {
        char *end;
        long count;

        errno = 0;
        count = strtol(argv[7], &end, 10);

        if (errno == ERANGE || end == argv[7]
            || *end != '\0' || count < 2 || count > 100000)
        {
            fprintf(stderr, "try between 2 - 100.000\n");
            return (1);
        }

        n = (int)count;

        printf("radius_pc,Q\n");

        for (i = 0; i < n; i++)
        {
            radius = galaxy.inner_radius
                + i * (galaxy.outer_radius - galaxy.inner_radius)
                / (n - 1);

            q = toomre_q(&galaxy, radius);

            printf("%.10g,%.10g\n", radius, q);
        }
    }
    else
    {
        q_in = toomre_q(&galaxy, galaxy.inner_radius);
        q_out = toomre_q(&galaxy, galaxy.outer_radius);

        printf("%.10g,%.10g\n", q_in, q_out);
    }

    return (0);
}

