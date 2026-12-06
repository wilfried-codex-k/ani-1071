#include <cstdio>

int main()
{
    int n = 0;
    long long positionA = 0;
    long long positionB = 0;
    int premiereDivergence = 0;
    int identiques = 0;

    if (scanf("%d", &n) != 1) n = 0;

    long long* mouvA = new long long[n > 0 ? n : 1];
    long long* mouvB = new long long[n > 0 ? n : 1];

    for (int i = 0; i < n; i++)
    {
        if (scanf("%lld %lld", &mouvA[i], &mouvB[i]) != 2)
        {
            n = i;
            break;
        }
    }

    long long bruit = 0;
    if (scanf("%lld", &bruit) != 1) bruit = 0;

    for (int t = 1; t <= n; t++)
    {
        positionA = positionA + mouvA[t - 1];
        positionB = positionB + mouvB[t - 1] + bruit;

        if (positionA == positionB)
        {
            printf("%d %lld %lld ok\n", t, positionA, positionB);
            identiques++;
        }
        else
        {
            printf("%d %lld %lld divergence\n", t, positionA, positionB);
            if (premiereDivergence == 0) premiereDivergence = t;
        }
    }

    printf("PREMIERE DIVERGENCE %d\n", premiereDivergence);
    printf("TOURS IDENTIQUES %d\n", identiques);
    if (identiques == n) printf("VERDICT DETERMINISTE\n");
    else printf("VERDICT ROMPU\n");

    delete[] mouvA;
    delete[] mouvB;
    return 0;
}
