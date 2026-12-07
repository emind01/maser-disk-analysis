#include "galaxy.h"
#include "dynamics.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <math.h>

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

    if (argc != 6)
    {
        fprintf(stderr,
            "Usage: %s <mass> <sigma_a> <sigma_a_error> <r_in> <r_out>\n",
            argv[0]);
        return (1);
    }

    if (parse_argument(argv[1], &galaxy.bh_mass) == -1 
        || parse_argument(argv[2], &galaxy.disk_sigma_a) == -1 
        || parse_argument(argv[3], &galaxy.disk_sigma_a_error) == -1 
        || parse_argument(argv[4], &galaxy.inner_radius) == -1 
        || parse_argument(argv[5], &galaxy.outer_radius) == -1 )
    {
        fprintf(stderr, "Invalid numerical argument\n");
        return (1);
    }    
    
    if (galaxy.bh_mass <= 0 || galaxy.disk_sigma_a_error < 0
        || galaxy.inner_radius <= 0
        || galaxy.outer_radius <= galaxy.inner_radius)
    {
        fprintf(stderr, "Invalid physical parameter\n");
        return (1);
    }

    q_in = toomre_q(&galaxy, galaxy.inner_radius);
    q_out = toomre_q(&galaxy, galaxy.outer_radius);

    printf("%.10g,%.10g\n", q_in, q_out);

    return (0);
}
