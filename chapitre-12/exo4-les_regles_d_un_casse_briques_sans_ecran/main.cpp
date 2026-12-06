#include <cstdio>

const int MAXB = 100000;

long long briques[MAXB];
bool cassee[MAXB];

int main()
{
    long long largeur = 0;
    long long hauteurBriques = 0;
    int nbBriques = 0;
    long long x = 0;
    long long y = 0;
    long long vx = 0;
    long long vy = 0;
    int tours = 0;
    int restantes = 0;
    int rebonds = 0;
    long long score = 0;

    if (scanf("%lld %lld", &largeur, &hauteurBriques) != 2) return 0;
    if (scanf("%d", &nbBriques) != 1) nbBriques = 0;
    if (nbBriques > MAXB) nbBriques = MAXB;

    for (int i = 0; i < nbBriques; i++)
    {
        if (scanf("%lld", &briques[i]) != 1) break;
        cassee[i] = false;
    }
    restantes = nbBriques;

    if (scanf("%lld %lld %lld %lld", &x, &y, &vx, &vy) != 4) return 0;
    if (scanf("%d", &tours) != 1) tours = 0;

    for (int t = 1; t <= tours; t++)
    {
        x = x + vx;
        y = y + vy;

        if (x < 0 || x > largeur)
        {
            vx = -vx;
            rebonds++;
        }

        if (y == hauteurBriques)
        {
            for (int i = 0; i < nbBriques; i++)
            {
                if (!cassee[i] && briques[i] == x)
                {
                    cassee[i] = true;
                    restantes--;
                    score = score + 10;
                    vy = -vy;
                    break;
                }
            }
        }

        printf("%d %lld %lld %lld\n", t, x, y, score);
    }

    printf("BRIQUES %d\n", restantes);
    printf("REBONDS %d\n", rebonds);
    printf("SCORE %lld\n", score);
    return 0;
}
