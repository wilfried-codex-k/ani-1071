#include <cstdio>

const int MAXV = 50;
const int MAXE = 1000;

char variables[MAXV][64];
char reference[MAXV][64];
char valeurs[MAXV][64];

char nomEssai[MAXE][64];
char resultat[MAXE][16];
int nbDiff[MAXE];
int variableDiff[MAXE];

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
    int k = 0;
    int n = 0;

    if (scanf("%d", &k) != 1) k = 0;
    if (k > MAXV) k = MAXV;
    for (int i = 0; i < k; i++)
    {
        if (scanf("%63s", variables[i]) != 1) return 0;
    }
    for (int i = 0; i < k; i++)
    {
        if (scanf("%63s", reference[i]) != 1) return 0;
    }

    if (scanf("%d", &n) != 1) n = 0;
    if (n > MAXE) n = MAXE;

    for (int e = 0; e < n; e++)
    {
        if (scanf("%63s", nomEssai[e]) != 1)
        {
            n = e;
            break;
        }
        nbDiff[e] = 0;
        variableDiff[e] = -1;
        for (int i = 0; i < k; i++)
        {
            if (scanf("%63s", valeurs[i]) != 1) return 0;
            if (!memes(valeurs[i], reference[i]))
            {
                nbDiff[e]++;
                variableDiff[e] = i;
            }
        }
        if (scanf("%15s", resultat[e]) != 1)
        {
            n = e;
            break;
        }
    }

    int indexReference = -1;
    for (int e = 0; e < n && indexReference < 0; e++)
    {
        if (nbDiff[e] == 0) indexReference = e;
    }

    int concluants = 0;
    int cause = -1;

    for (int e = 0; e < n; e++)
    {
        const char* etiquette = "INUTILISABLE";

        if (nbDiff[e] == 0)
        {
            etiquette = "REFERENCE";
        }
        else if (nbDiff[e] == 1 && indexReference >= 0)
        {
            etiquette = "CONCLUANT";
            concluants++;
            if (cause < 0 && !memes(resultat[e], resultat[indexReference])) cause = variableDiff[e];
        }

        printf("%s %d %s\n", nomEssai[e], nbDiff[e], etiquette);
    }

    printf("CONCLUANTS %d\n", concluants);
    if (cause >= 0) printf("CAUSE %s\n", variables[cause]);
    else printf("CAUSE aucune\n");
    return 0;
}
