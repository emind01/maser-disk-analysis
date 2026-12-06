#ifndef CSV_READER_H
# define CSV_READER_H

#include "galaxy.h"
#include <stddef.h>

int	parse_galaxy(char	*line, t_galaxy *galaxy);
int	load_galaxies(const char	*filename, t_galaxy	**galaxies, size_t	*count);

#endif