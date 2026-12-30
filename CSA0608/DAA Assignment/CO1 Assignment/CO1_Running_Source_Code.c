/*
 * CO1 – ShopSphere Scalability Audit
 * Student: MOHAMED RAYHAN S.T.
 * Register No.: 192521326
 *
 * This program calculates the operation-count estimates used in the report.
 * It is an analysis/estimation program, not a complete e-commerce platform.
 */
#include <stdio.h>
#include <math.h>

int main(void) {
    const double n = 1000000.0;
    const double rate = 100000000.0; /* basic operations per second */

    /* M1: exact number of pairwise comparisons */
    double m1 = n * (n - 1.0) / 2.0;

    /* M2: sum 1 + 2 + 4 + ... + largest power of 2 below n */
    unsigned long long m2 = 0;
    unsigned long long i = 1;
    while (i < (unsigned long long)n) {
        m2 += i;
        i *= 2;
    }

    /* S2: maximum comparisons for ordinary binary search */
    unsigned long long remaining = (unsigned long long)n;
    unsigned long long s2 = 0;
    while (remaining > 0) {
        s2++;
        remaining /= 2;
    }

    /* Asymptotic leading-term estimates for M4 and M5 */
    double logn = log(n) / log(2.0);
    double m4_current = n * n;
    double m4_redesign = n * logn;
    double m5 = n * logn * logn;

    printf("SHOPSPHERE SCALABILITY AUDIT (n = %.0f)\n", n);
    printf("--------------------------------------\n");
    printf("M1 comparisons: %.0f\n", m1);
    printf("M1 estimated time: %.3f seconds\n", m1 / rate);

    printf("\nM2 Audit operations: %llu\n", m2);
    printf("M2 estimated time: %.8f seconds\n", (double)m2 / rate);

    printf("\nS2 binary-search maximum comparisons: %llu\n", s2);
    printf("S2 estimated time: %.10f seconds\n", (double)s2 / rate);

    printf("\nM4 current design (Theta(n^2) leading term): %.0f operations\n",
           m4_current);
    printf("M4 current estimated time: %.3f seconds\n", m4_current / rate);

    printf("\nM4 redesigned (Theta(n log2 n) leading term): %.0f operations\n",
           m4_redesign);
    printf("M4 redesigned estimated time: %.3f seconds\n",
           m4_redesign / rate);

    printf("\nM5 (Theta(n log2^2 n) leading term): %.0f operations\n", m5);
    printf("M5 estimated time: %.3f seconds\n", m5 / rate);

    printf("\n10-minute operation budget: %.0f operations\n", 600.0 * rate);
    return 0;
}
