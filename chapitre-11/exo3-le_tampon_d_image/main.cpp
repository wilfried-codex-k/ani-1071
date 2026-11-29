#include <cstdio>

int main()
{
    long long largeur = 0;
    long long hauteur = 0;
    long long octets = 0;
    int n = 0;
    int dedans = 0;

    if (scanf("%lld %lld %lld", &largeur, &hauteur, &octets) != 3) return 0;
    if (scanf("%d", &n) != 1) n = 0;

    for (int i = 0; i < n; i++)
    {
        long long x = 0;
        long long y = 0;
        if (scanf("%lld %lld", &x, &y) != 2) break;

        if (x >= 0 && x <= largeur - 1 && y >= 0 && y <= hauteur - 1)
        {
            long long indice = y * largeur + x;
            printf("%lld\n", indice * octets);
            dedans++;
        }
        else
        {
            printf("HORS\n");
        }
    }

    printf("LIGNE %lld\n", largeur * octets);
    printf("TAILLE %lld\n", largeur * hauteur * octets);
    printf("DEDANS %d\n", dedans);
    return 0;
}
