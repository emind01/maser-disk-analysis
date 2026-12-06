#include "csv_reader.h"
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <stdio.h>
#include <sys/types.h>
#include <stdint.h>

static	int	parse_double(char **cursor, double *value, int	last)
{
	char	*end;
	double	number;

	if (cursor == NULL || *cursor == NULL || value == NULL)
		return (-1);

	errno = 0;
	number = strtod(*cursor, &end);

	if (end == *cursor || errno == ERANGE)
		return (-1);

	if (last)
	{
		if (*end != '\0' && *end != '\n' && *end != '\r')
			return (-1);
	}
	else
	{
		if (*end != ',')
			return (-1);
		*cursor = end + 1;
	}

	*value = number;
	return (0);
}

int	parse_galaxy(char	*line, t_galaxy *galaxy)
{
	char	*comma;
	char	*cursor;
	t_galaxy	parsed;

	if (line == NULL || galaxy == NULL)
		return (-1);

	comma = strchr(line, ',');
	if (comma == NULL)
		return (-1);

	if (comma == line || (size_t)(comma - line) >= sizeof(galaxy->name))
		return (-1);
		
	*comma = '\0';
	strcpy(parsed.name, line);

	cursor = comma + 1;

    if (parse_double(&cursor, &parsed.bh_mass, 0) == -1)
        return (-1);
    if (parse_double(&cursor, &parsed.disk_sigma_a, 0) == -1)
        return (-1);
    if (parse_double(&cursor, &parsed.disk_sigma_a_error, 0) == -1)
        return (-1);
    if (parse_double(&cursor, &parsed.inner_radius, 0) == -1)
        return (-1);
    if (parse_double(&cursor, &parsed.outer_radius, 1) == -1)
        return (-1);

    if (parsed.bh_mass <= 0.0 ||
        parsed.disk_sigma_a_error < 0.0 ||
        parsed.inner_radius <= 0.0 ||
        parsed.outer_radius <= parsed.inner_radius)
        return (-1);

    *galaxy = parsed;
    return (0);
}

int	load_galaxies(const char	*filename, t_galaxy	**galaxies, size_t	*count)
{
	FILE		*file;
	char		*line;
	size_t		capacity;
	ssize_t		length;
	t_galaxy	galaxy;
	t_galaxy	*array;
	t_galaxy	*temp;
	size_t		galaxy_count;
	size_t		array_capacity;

	if (filename == NULL || galaxies == NULL || count == NULL)
		return (-1);
	
	file = fopen(filename, "r");
	if (file == NULL)
		return (-1);

	line = NULL;
	capacity = 0;
	array = NULL;
	galaxy_count = 0;
	array_capacity = 0;

	length = getline(&line, &capacity, file);
	if (length == -1)
		goto error;

	while ((length = getline(&line, &capacity, file)) !=-1 )
	{
		if (parse_galaxy(line, &galaxy) == -1)
			goto error;

		if (galaxy_count == array_capacity)
		{
			if (array_capacity == 0)
				array_capacity = 4;
			else 
			{
				if (array_capacity > SIZE_MAX / 2)
					goto error;
				array_capacity *= 2;
			}

			if (array_capacity > SIZE_MAX / sizeof(t_galaxy))
				goto error;

			temp = realloc(array, array_capacity * sizeof(t_galaxy));
			if (temp == NULL)
				goto error;

			array = temp;
		}

		array[galaxy_count] = galaxy;
		galaxy_count++;
	}

	if (ferror(file) || galaxy_count == 0)
		goto error;

	if (fclose(file) != 0)
    {
        free(line);
        free(array);
        return (-1);
    }

	free(line);
    *galaxies = array;
    *count = galaxy_count;
    return (0);
error:
    free(array);
    free(line);
    fclose(file);
    return (-1);
}