
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "galaxy.h"
#include "dynamics.h"

static int nearly_equal(double a, double b)
{
    double scale;

    scale = fmax(1.0, fmax(fabs(a), fabs(b)));
    return (isfinite(a) && isfinite(b)
        && fabs(a - b) <= 1e-10 * scale);
}

int main(void)
{
    const t_galaxy galaxy = {
        .name = "NGC 4258",
        .bh_mass = 38350000.0,
        .disk_sigma_a = 720000.0,
        .disk_sigma_a_error = 140000.0,
        .inner_radius = 0.1053,
        .outer_radius = 0.2977
    };

    const double r_in = galaxy.inner_radius;
    const double r_out = galaxy.outer_radius;
    const double r0 = (r_in + r_out) / 2.0;
    const double q = 0.5;

    double T0;
    double Q_old;
    double Q_new;
    double Q_in_0;
    double Q_out_0;
    double Q_in;
    double Q_out;

    /*
     * Match the reference sound speed of the old model.
     * Start with 1000 K and infer the equivalent T0.
     */
    Q_old = toomre_q(&galaxy, r0);
    Q_new = toomre_q_temperature(&galaxy, r0, r0, 1000.0, 0.0);

    assert(isfinite(Q_old) && Q_old > 0.0);
    assert(isfinite(Q_new) && Q_new > 0.0);

    T0 = 1000.0 * pow(Q_old / Q_new, 2.0);

    // Test 1: q = 0 reproduces the original Q
    assert(nearly_equal(
        toomre_q_temperature(&galaxy, r_in, r0, T0, 0.0),
        toomre_q(&galaxy, r_in)));

    assert(nearly_equal(
        toomre_q_temperature(&galaxy, r_out, r0, T0, 0.0),
        toomre_q(&galaxy, r_out)));

    printf("Test 1 passed: baseline recovered\n");


    // Test 2: Q(r0) is independent of q
    assert(nearly_equal(
        toomre_q_temperature(&galaxy, r0, r0, T0, 0.0),
        toomre_q_temperature(&galaxy, r0, r0, T0, q)));

    printf("Test 2 passed: reference radius invariant\n");

    Q_in_0 = toomre_q_temperature(&galaxy, r_in, r0, T0, 0.0);
    Q_out_0 = toomre_q_temperature(&galaxy, r_out, r0, T0, 0.0);

    Q_in = toomre_q_temperature(&galaxy, r_in, r0, T0, q);
    Q_out = toomre_q_temperature(&galaxy, r_out, r0, T0, q);

    // Test 3: Q increases inside r0 for positive q
    assert(Q_in > Q_in_0);
    printf("Test 3 passed: inner Q increases\n");

    // Test 4: Q decreases outside r0 for positive q
    assert(Q_out < Q_out_0);
    printf("Test 4 passed: outer Q decreases\n");

    // Test 5: verify analytical correction factor
    assert(nearly_equal(
        Q_in / Q_in_0,
        pow(r_in / r0, -q / 2.0)));

    assert(nearly_equal(
        Q_out / Q_out_0,
        pow(r_out / r0, -q / 2.0)));

    printf("Test 5 passed: analytical ratio verified\n");

    printf("\nAll Toomre temperature tests passed!\n");
    printf("Reference temperature: %.4f K\n", T0);
    printf("Q_inner (q=0): %.6f\n", Q_in_0);
    printf("Q_inner (q=0.5): %.6f\n", Q_in);
    printf("Q_outer (q=0): %.6f\n", Q_out_0);
    printf("Q_outer (q=0.5): %.6f\n", Q_out);

    return (0);
}
