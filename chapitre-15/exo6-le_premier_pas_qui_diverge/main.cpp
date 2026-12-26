#include <cstdio>

int main() {
    long long tolerance = 0, n = 0;
    if (scanf("%lld %lld", &tolerance, &n) != 2) return 0;

    long long premier = 0, divergents = 0, dernier = 0;
    for (long long pas = 1; pas <= n; pas++) {
        long long original = 0, rejeu = 0;
        if (scanf("%lld %lld", &original, &rejeu) != 2) break;
        long long ecart = original - rejeu;
        if (ecart < 0) ecart = -ecart;
        dernier = ecart;
        if (ecart > tolerance) {
            printf("%lld %lld %lld %lld\n", pas, original, rejeu, ecart);
            if (premier == 0) premier = pas;
            divergents++;
        }
    }

    printf("PREMIER %lld\n", premier);
    printf("DIVERGENTS %lld\n", divergents);
    printf("ECART FINAL %lld\n", dernier);
    return 0;
}
