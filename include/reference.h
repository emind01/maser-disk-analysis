#ifndef REFERENCE_H
# define REFERENCE_H

# include <stddef.h>

typedef struct s_toomre_reference
{
    char    name[64];
    double  sigma_v;
    double  kappa_in;
    double  kappa_out;
    double  q_in_cs;
    double  q_out_cs;
    double  q_in_sigma_v;
    double  q_out_sigma_v;
    int is_upper_limit;
}   t_toomre_reference;

int parse_reference(char *line, t_toomre_reference *reference);
int load_references(const char *filename, t_toomre_reference **references, size_t *count);

#endif