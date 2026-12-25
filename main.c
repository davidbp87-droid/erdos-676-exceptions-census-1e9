// Erdős #676 finite census: exceptions n<=X not of form a*p^2+b,
// p prime, a>=1, 0<=b<p. Segmented marking of intervals [a p^2, a p^2+p-1].
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

static uint64_t fnv_update(uint64_t h, uint64_t v) {
    for (int i = 0; i < 8; i++) { h ^= (v >> (8*i)) & 0xff; h *= 1099511628211ULL; }
    return h;
}

int main(int argc, char **argv) {
    long long X = argc > 1 ? atoll(argv[1]) : 200000000LL;
    const char *outpath = argc > 2 ? argv[2] : "data/summary.csv";
    const char *smallpath = argc > 3 ? argv[3] : "data/exceptions_upto_1e6.txt";
    long long BLOCK = 10000000LL;
    int SQ = (int)sqrt((double)X) + 1;
    char *comp = calloc(SQ + 1, 1);
    int *primes = malloc(sizeof(int) * (SQ + 1)); int np = 0;
    for (int i = 2; i <= SQ; i++) if (!comp[i]) {
        primes[np++] = i;
        if (1LL * i * i <= SQ) for (int j = i*i; j <= SQ; j += i) comp[j] = 1;
    }
    unsigned char *rep = malloc(BLOCK);
    FILE *small = fopen(smallpath, "w");
    if (!rep || !small) return 1;
    long long total = 0, largest = 0;
    uint64_t hash = 1469598103934665603ULL;
    // decade counts [10^k,10^{k+1}) and dyadic counts
    long long decade[20] = {0}, dyadic[40] = {0};
    for (long long L = 1; L <= X; L += BLOCK) {
        long long R = L + BLOCK - 1; if (R > X) R = X;
        memset(rep, 0, R - L + 1);
        for (int i = 0; i < np; i++) {
            long long p = primes[i], p2 = p * p;
            if (p2 > R && p > R) break;
            long long a_min = (L - p + 1 + p2 - 1) / p2; if (a_min < 1) a_min = 1;
            long long a_max = R / p2;
            for (long long a = a_min; a <= a_max; a++) {
                long long s = a * p2, e = s + p - 1;
                if (e < L || s > R) continue;
                if (s < L) s = L;
                if (e > R) e = R;
                memset(rep + (s - L), 1, e - s + 1);
            }
        }
        for (long long n = L; n <= R; n++) if (!rep[n - L]) {
            total++; largest = n;
            hash = fnv_update(hash, (uint64_t)n);
            long long t = n; int k = 0; while (t >= 10) { t /= 10; k++; }
            decade[k]++;
            dyadic[63 - __builtin_clzll(n)]++;
            if (n <= 1000000) fprintf(small, "%lld\n", n);
        }
    }
    fclose(small);
    FILE *out = fopen(outpath, "w"); if (!out) return 1;
    fprintf(out, "kind,lo,hi_exclusive,exceptions\n");
    long long pow10 = 1;
    for (int k = 0; k < 20; k++) {
        if (pow10 > X) break;
        long long hi = pow10 * 10; if (hi > X + 1) hi = X + 1;
        fprintf(out, "decade,%lld,%lld,%lld\n", pow10, hi, decade[k]);
        pow10 *= 10;
    }
    for (int k = 0; k < 40; k++) {
        long long lo = 1LL << k; if (lo > X) break;
        long long hi = lo << 1; if (hi > X + 1) hi = X + 1;
        fprintf(out, "dyadic,%lld,%lld,%lld\n", lo, hi, dyadic[k]);
    }
    fclose(out);
    printf("X=%lld exceptions=%lld largest=%lld density=%.8f\n", X, total, largest, (double)total / X);
    printf("fnv1a64_exceptions_le64=%016llx\n", (unsigned long long)hash);
    pow10 = 1;
    for (int k = 0; k < 20 && pow10 <= X; k++) {
        long long hi = pow10 * 10; if (hi > X + 1) hi = X + 1;
        printf("decade [%lld,%lld) exceptions=%lld density=%.8f\n", pow10, hi, decade[k], (double)decade[k]/(hi-pow10));
        pow10 *= 10;
    }
    return 0;
}
