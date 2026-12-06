#include "reference.h"
#include "csv_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/types.h>
#include <errno.h>

static int parse_reference_double(char **cursor, double *value,
                                  int last, int *is_upper_limit)
{
    if (**cursor == '<')
    {
        *is_upper_limit = 1;
        (*cursor)++;
    }
    return (parse_double(cursor, value, last));
}

int parse_reference(char *line, t_toomre_reference *reference)
{
    char                *comma;
    char                *cursor;
    t_toomre_reference  parsed;

    if (line == NULL || reference == NULL)
        return (-1);

    comma = strchr(line, ',');
    if (comma == NULL)
        return (-1);

    if (comma == line ||
        (size_t)(comma - line) >= sizeof(parsed.name))
        return (-1);

    *comma = '\0';
    strcpy(parsed.name, line);
    cursor = comma + 1;

    parsed.is_upper_limit = 0;

    if (parse_reference_double(&cursor, &parsed.sigma_v, 0, &parsed.is_upper_limit) == -1)
        return (-1);
    if (parse_reference_double(&cursor, &parsed.kappa_in, 0, &parsed.is_upper_limit) == -1)
        return (-1);
    if (parse_reference_double(&cursor, &parsed.kappa_out, 0, &parsed.is_upper_limit) == -1)
        return (-1);
    if (parse_reference_double(&cursor, &parsed.q_in_cs, 0, &parsed.is_upper_limit) == -1)
        return (-1);
    if (parse_reference_double(&cursor, &parsed.q_out_cs, 0, &parsed.is_upper_limit) == -1)
        return (-1);
    if (parse_reference_double(&cursor, &parsed.q_in_sigma_v, 0, &parsed.is_upper_limit) == -1)
        return (-1);
    if (parse_reference_double(&cursor, &parsed.q_out_sigma_v, 1, &parsed.is_upper_limit) == -1)
        return (-1);

    *reference = parsed;
    return (0);
}

int load_references(const char *filename, t_toomre_reference **references, size_t *count)
{
    FILE                *file;
    char                *line;
    size_t              line_capacity;
    ssize_t             length;
    t_toomre_reference  reference;
    t_toomre_reference  *array;
    t_toomre_reference  *temp;
    size_t              reference_count;
    size_t              array_capacity;

    if (filename == NULL || references == NULL || count == NULL)
        return (-1);

    file = fopen(filename, "r");
    if (file == NULL)
        return (-1);

    line = NULL;
    line_capacity = 0;
    array = NULL;
    reference_count = 0;
    array_capacity = 0;

    length = getline(&line, &line_capacity, file);
    if (length == -1)
        goto error;

    while ((length = getline(&line, &line_capacity, file)) != -1)
    {
        if (parse_reference(line, &reference) == -1)
            goto error;

        if (reference_count == array_capacity)
        {
            if (array_capacity == 0)
                array_capacity = 4;
            else
            {
                if (array_capacity > SIZE_MAX / 2)
                    goto error;
                array_capacity *= 2;
            }

            if (array_capacity > SIZE_MAX / sizeof(*array))
                goto error;

            temp = realloc(array, array_capacity * sizeof(*array));
            if (temp == NULL)
                goto error;
            array = temp;
        }

        array[reference_count] = reference;
        reference_count++;
    }

    if (ferror(file) || reference_count == 0)
        goto error;

    if (fclose(file) != 0)
    {
        free(line);
        free(array);
        return (-1);
    }

    free(line);
    *references = array;
    *count = reference_count;
    return (0);

error:
    free(array);
    free(line);
    fclose(file);
    return (-1);
}
