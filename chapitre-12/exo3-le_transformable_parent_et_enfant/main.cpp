#include <cstdio>

const int MAXO = 2000;

char noms[MAXO][64];
long long posX[MAXO];
long long posY[MAXO];
long long echelle[MAXO];

bool memes(const char* a, const char* b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

int main()
{
    int n = 0;
    int racines = 0;

    if (scanf("%d", &n) != 1) n = 0;
    if (n > MAXO) n = MAXO;

    for (int i = 0; i < n; i++)
    {
        char parent[64];
        long long lx = 0;
        long long ly = 0;
        long long ls = 0;
        if (scanf("%63s %63s %lld %lld %lld", noms[i], parent, &lx, &ly, &ls) != 5) break;

        int p = -1;
        for (int k = 0; k < i; k++)
        {
            if (memes(noms[k], parent)) p = k;
        }

        if (p < 0)
        {
            posX[i] = lx;
            posY[i] = ly;
            echelle[i] = ls;
            racines++;
        }
        else
        {
            echelle[i] = echelle[p] * ls / 1000;
            posX[i] = posX[p] + echelle[p] * lx / 1000;
            posY[i] = posY[p] + echelle[p] * ly / 1000;
        }

        printf("%s %lld %lld %lld\n", noms[i], posX[i], posY[i], echelle[i]);
    }

    printf("RACINES %d\n", racines);
    return 0;
}
