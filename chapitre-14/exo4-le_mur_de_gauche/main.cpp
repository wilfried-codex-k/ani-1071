#include <cstdio>

const int MAXC = 10000;

char couloir[MAXC];
int longueurCouloir = 0;

long long plancher(long long p)
{
    long long c = p / 1000;
    if (p < 0 && p % 1000 != 0) c--;
    return c;
}

bool mur(long long colonne)
{
    if (colonne < 0 || colonne >= longueurCouloir) return true;
    return couloir[colonne] == '#';
}

void simuler(const char* nom, bool tronque, long long x, long long demi, long long v, long long n)
{
    long long sortieMax = 0;
    int arrets = 0;

    for (long long pas = 0; pas < n; pas++)
    {
        x = x - v;
        long long bord = x - demi;
        long long colonne = tronque ? bord / 1000 : plancher(bord);

        if (mur(colonne))
        {
            x = (colonne + 1) * 1000 + demi;
            arrets++;
        }

        bord = x - demi;
        if (bord < 0)
        {
            long long sortie = 0 - bord;
            if (sortie > sortieMax) sortieMax = sortie;
        }
    }

    printf("%s %lld SORTIE %lld ARRETS %d\n", nom, x, sortieMax, arrets);
}

int main()
{
    long long x = 0;
    long long demi = 0;
    long long v = 0;
    long long n = 0;

    if (scanf("%9999s", couloir) != 1) return 0;
    while (couloir[longueurCouloir] != '\0') longueurCouloir++;

    if (scanf("%lld %lld %lld %lld", &x, &demi, &v, &n) != 4) return 0;

    simuler("TRONQUE", true, x, demi, v, n);
    simuler("PLANCHER", false, x, demi, v, n);
    return 0;
}
