#include <cstdio>

int main()
{
    long long largeur = 0;
    long long hauteur = 0;
    int n = 0;
    int dedans = 0;
    int hors = 0;

    if (scanf("%lld %lld", &largeur, &hauteur) != 2) return 0;
    if (scanf("%d", &n) != 1) n = 0;

    for (int i = 0; i < n; i++)
    {
        long long mathX = 0;
        long long mathY = 0;
        if (scanf("%lld %lld", &mathX, &mathY) != 2) break;

        long long ecranX = mathX;
        long long ecranY = hauteur - 1 - mathY;

        printf("%lld %lld\n", ecranX, ecranY);

        if (ecranX >= 0 && ecranX <= largeur - 1 && ecranY >= 0 && ecranY <= hauteur - 1) dedans++;
        else hors++;
    }

    printf("DEDANS %d\n", dedans);
    printf("HORS ECRAN %d\n", hors);
    return 0;
}
