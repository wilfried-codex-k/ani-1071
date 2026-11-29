#include <cstdio>

long long borner(long long valeur)
{
    if (valeur < 0) return 0;
    if (valeur > 255) return 255;
    return valeur;
}

int main()
{
    long long base[3];
    long long lampe[3];
    int n = 0;
    int eclairees = 0;
    int sombres = 0;

    for (int i = 0; i < 3; i++)
    {
        if (scanf("%lld", &base[i]) != 1) return 0;
    }
    for (int i = 0; i < 3; i++)
    {
        if (scanf("%lld", &lampe[i]) != 1) return 0;
    }
    if (scanf("%d", &n) != 1) n = 0;

    for (int s = 0; s < n; s++)
    {
        long long normale[3];
        if (scanf("%lld %lld %lld", &normale[0], &normale[1], &normale[2]) != 3) break;

        long long somme = normale[0] * lampe[0] + normale[1] * lampe[1] + normale[2] * lampe[2];
        long long lumiere = somme / 1000;
        if (lumiere < 0) lumiere = 0;

        if (lumiere > 0) eclairees++;
        else sombres++;

        printf("%lld %lld %lld %lld\n", lumiere,
               borner(base[0] * lumiere / 1000),
               borner(base[1] * lumiere / 1000),
               borner(base[2] * lumiere / 1000));
    }

    printf("ECLAIREES %d\n", eclairees);
    printf("SOMBRES %d\n", sombres);
    return 0;
}
