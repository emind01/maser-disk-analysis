#include "csv_utils.h"
#include <stdlib.h>
#include <errno.h>

int	parse_double(char **cursor, double *value, int	last)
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
