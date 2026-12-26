#include <cstdio>

int main() {
    long long pasSimulation = 0, pasAffichage = 0, n = 0;
    if (scanf("%lld %lld %lld", &pasSimulation, &pasAffichage, &n) != 3) return 0;

    long long* positions = new long long[n > 0 ? n : 1];
    for (long long i = 0; i < n; i++)
        if (scanf("%lld", &positions[i]) != 1) return 0;

    long long images = 0, saut = 0;
    for (long long i = 1; i < n; i++) {
        long long ecart = positions[i] - positions[i - 1];
        if (ecart < 0) ecart = -ecart;
        if (ecart > saut) saut = ecart;
    }

    if (n >= 2 && pasSimulation > 0 && pasAffichage > 0) {
        long long instant = 0;
        while (instant < (n - 1) * pasSimulation) {
            long long pas = instant / pasSimulation;
            long long fraction = (instant % pasSimulation) * 1000 / pasSimulation;
            long long depart = positions[pas];
            long long arrivee = positions[pas + 1];
            long long position = depart + (arrivee - depart) * fraction / 1000;
            printf("%lld %lld %lld %lld\n", images, instant, fraction, position);
            images++;
            instant = images * pasAffichage;
        }
    }

    printf("IMAGES %lld\n", images);
    printf("SANS INTERPOLATION %lld\n", saut);
    delete[] positions;
    return 0;
}
