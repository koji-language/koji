/* The same program as fannkuch.kj, in C. */
#include <stdio.h>

static void fannkuch(int n, long *checksum, int *maxFlips) {
    int perm[32], perm1[32], count[32];
    for (int i = 0; i < n; i++) {
        perm[i] = 0;
        perm1[i] = i;
        count[i] = 0;
    }
    long sum = 0;
    int most = 0;
    long permCount = 0;
    int r = n;
    for (;;) {
        while (r != 1) {
            count[r - 1] = r;
            r -= 1;
        }
        for (int i = 0; i < n; i++) perm[i] = perm1[i];
        int flips = 0;
        int k = perm[0];
        while (k != 0) {
            int i = 0, j = k;
            while (i < j) {
                int t = perm[i];
                perm[i] = perm[j];
                perm[j] = t;
                i += 1;
                j -= 1;
            }
            flips += 1;
            k = perm[0];
        }
        if (flips > most) most = flips;
        sum += permCount % 2 == 0 ? flips : -flips;
        for (;;) {
            if (r == n) {
                *checksum = sum;
                *maxFlips = most;
                return;
            }
            int first = perm1[0];
            for (int i = 0; i < r; i++) perm1[i] = perm1[i + 1];
            perm1[r] = first;
            count[r] -= 1;
            if (count[r] > 0) break;
            r += 1;
        }
        permCount += 1;
    }
}

int main(void) {
    long checksum;
    int maxFlips;
    fannkuch(10, &checksum, &maxFlips);
    printf("%ld\nflips: %d\n", checksum, maxFlips);
    return 0;
}
