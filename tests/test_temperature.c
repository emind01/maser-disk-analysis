#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "dynamics.h"

int main(void)
{
    const double r_in = 0.1053;
    const double r_out = 0.2977;
    const double r0 = (r_in + r_out) / 2.0;
    const double T0 = 1000.0;
    const double tol = 1e-9;

    // Test 1: q = 0 -> constant temperature
    assert(fabs(temperature_profile(r_in, r0, T0, 0.0) - T0) < tol);
    assert(fabs(temperature_profile(r_out, r0, T0, 0.0) - T0) < tol);

    // Test 2: T(r0) = T0 for any q
    assert(fabs(temperature_profile(r0, r0, T0, 0.5) - T0) < tol);
    assert(fabs(temperature_profile(r0, r0, T0, 1.0) - T0) < tol);

    // Test 3: for q > 0, temperature decreases outward
    double T_in = temperature_profile(r_in, r0, T0, 0.5);
    double T_out = temperature_profile(r_out, r0, T0, 0.5);

    assert(T_in > T0);
    assert(T_out < T0);
    assert(T_in > T_out);

    // Test 4: q = 1 -> T(r) = T0 * r0 / r
    double expected = T0 * r0 / r_out;
    double calculated = temperature_profile(r_out, r0, T0, 1.0);

    assert(fabs(calculated - expected) < tol);

    printf("All temperature profile tests passed!\n");

    return 0;
}
