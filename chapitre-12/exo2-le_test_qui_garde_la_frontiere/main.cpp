#include <cstdio>

const int MAXM = 500;
const int MAXE = 20000;

char noms[MAXM][64];
char camps[MAXM][16];
int arOwner[MAXE];
char arNom[MAXE][64];
int arCible[MAXE];
int nbAretes = 0;
int n = 0;

int premierInterdit[MAXM];
bool calcule[MAXM];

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

int trouver(const char* nom)
{
    for (int i = 0; i < n; i++)
    {
        if (memes(noms[i], nom)) return i;
    }
    return -1;
}

bool interdit(int m)
{
    return memes(camps[m], "ECRAN") || memes(camps[m], "MOTEUR");
}

int chercher(int m)
{
    if (calcule[m]) return premierInterdit[m];

    int resultat = -1;
    for (int e = 0; e < nbAretes && resultat < 0; e++)
    {
        if (arOwner[e] != m) continue;
        int c = arCible[e];
        if (c < 0) continue;

        if (interdit(c))
        {
            resultat = c;
        }
        else if (memes(camps[c], "REGLES"))
        {
            int r = chercher(c);
            if (r >= 0) resultat = r;
        }
    }

    calcule[m] = true;
    premierInterdit[m] = resultat;
    return resultat;
}

int main()
{
    int violations = 0;

    if (scanf("%d", &n) != 1) n = 0;
    if (n > MAXM) n = MAXM;

    for (int i = 0; i < n; i++)
    {
        int k = 0;
        if (scanf("%63s %15s %d", noms[i], camps[i], &k) != 3) break;
        for (int j = 0; j < k; j++)
        {
            char nom[64];
            if (scanf("%63s", nom) != 1) break;
            if (nbAretes < MAXE)
            {
                arOwner[nbAretes] = i;
                int m = 0;
                while (nom[m] != '\0')
                {
                    arNom[nbAretes][m] = nom[m];
                    m++;
                }
                arNom[nbAretes][m] = '\0';
                nbAretes++;
            }
        }
    }

    for (int e = 0; e < nbAretes; e++) arCible[e] = trouver(arNom[e]);

    for (int m = 0; m < n; m++)
    {
        if (!memes(camps[m], "REGLES")) continue;
        int cible = chercher(m);
        if (cible >= 0)
        {
            printf("VIOLATION %s vers %s\n", noms[m], noms[cible]);
            violations++;
        }
    }

    printf("VIOLATIONS %d\n", violations);
    if (violations == 0) printf("VERDICT TENUE\n");
    else printf("VERDICT ROMPUE\n");
    return 0;
}
