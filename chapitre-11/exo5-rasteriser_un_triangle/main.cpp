#include <cstdio>

long long arete(long long ax, long long ay, long long bx, long long by, long long px, long long py)
{
    return (bx - ax) * (py - ay) - (by - ay) * (px - ax);
}

int main()
{
    long long largeur = 0;
    long long hauteur = 0;
    long long sx[3];
    long long sy[3];
    int pixels = 0;

    if (scanf("%lld %lld", &largeur, &hauteur) != 2) return 0;
    for (int i = 0; i < 3; i++)
    {
        if (scanf("%lld %lld", &sx[i], &sy[i]) != 2) return 0;
    }

    if (largeur <= 0 || hauteur <= 0)
    {
        printf("PIXELS 0\n");
        return 0;
    }

    long long aire = arete(sx[0], sy[0], sx[1], sy[1], sx[2], sy[2]);

    for (long long y = 0; y < hauteur; y++)
    {
        for (long long x = 0; x < largeur; x++)
        {
            bool dedans = false;
            if (aire != 0)
            {
                long long e0 = arete(sx[0], sy[0], sx[1], sy[1], x, y);
                long long e1 = arete(sx[1], sy[1], sx[2], sy[2], x, y);
                long long e2 = arete(sx[2], sy[2], sx[0], sy[0], x, y);
                bool tousPositifs = (e0 >= 0 && e1 >= 0 && e2 >= 0);
                bool tousNegatifs = (e0 <= 0 && e1 <= 0 && e2 <= 0);
                dedans = tousPositifs || tousNegatifs;
            }

            if (dedans)
            {
                printf("#");
                pixels++;
            }
            else
            {
                printf(".");
            }
        }
        printf("\n");
    }

    printf("PIXELS %d\n", pixels);
    return 0;
}
