#include <cstdio>

int main()
{
    int n = 0;
    long long ecartTotal = 0;
    int aMesurer = 0;

    if (scanf("%d", &n) != 1) n = 0;

    for (int i = 0; i < n; i++)
    {
        char nom[256];
        long long tailleDebug = 0;
        long long tailleRelease = 0;
        long long vitesseDebug = 0;
        long long vitesseRelease = 0;

        if (scanf("%255s %lld %lld %lld %lld", nom, &tailleDebug, &tailleRelease, &vitesseDebug, &vitesseRelease) != 5) break;

        long long ecart = tailleDebug - tailleRelease;

        long long rapportTailles = 0;
        if (tailleDebug != 0 && tailleRelease != 0) rapportTailles = tailleDebug * 100 / tailleRelease;

        long long rapportVitesses = 0;
        if (vitesseDebug != 0) rapportVitesses = vitesseRelease * 100 / vitesseDebug;

        ecartTotal = ecartTotal + ecart;
        if (rapportVitesses != 100) aMesurer++;

        printf("%s %lld %lld %lld\n", nom, ecart, rapportTailles, rapportVitesses);
    }

    printf("ECART TOTAL %lld\n", ecartTotal);
    printf("A MESURER EN RELEASE %d\n", aMesurer);
    return 0;
}
