#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "dynamics.h"

int main(void)
{
    const double tol = 1e-10;

    assert(fabs(sound_speed(400.0) - 1.6) < tol);
    assert(fabs(sound_speed(1000.0) - 0.08 * sqrt(1000.0)) < tol);
    assert(sound_speed(1000.0) > sound_speed(400.0));

    printf("All sound speed tests passed!\n");
    return 0;
}
