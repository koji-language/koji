/* The same program as spectralnorm.kj, in C. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static double entry(long i, long j) { return 1.0 / (double)((i + j) * (i + j + 1) / 2 + i + 1); }

static void times(const double *v, double *out, int n) {
    for (int i = 0; i < n; i++) {
        double sum = 0;
        for (int j = 0; j < n; j++) sum += entry(i, j) * v[j];
        out[i] = sum;
    }
}

static void timesTransposed(const double *v, double *out, int n) {
    for (int i = 0; i < n; i++) {
        double sum = 0;
        for (int j = 0; j < n; j++) sum += entry(j, i) * v[j];
        out[i] = sum;
    }
}

int main(void) {
    int n = 2000;
    double *u = malloc(n * sizeof(double)), *v = malloc(n * sizeof(double)), *w = malloc(n * sizeof(double));
    for (int i = 0; i < n; i++) u[i] = 1;
    for (int k = 0; k < 10; k++) {
        times(u, w, n);
        timesTransposed(w, v, n);
        times(v, w, n);
        timesTransposed(w, u, n);
    }
    double vbv = 0, vv = 0;
    for (int i = 0; i < n; i++) {
        vbv += u[i] * v[i];
        vv += v[i] * v[i];
    }
    printf("%ld\n", (long)(sqrt(vbv / vv) * 1000000000.0));
    free(u);
    free(v);
    free(w);
    return 0;
}
