#include <cstdio>

const int MAXN = 2000;

char demandees[MAXN][256];
char dossier[MAXN][256];
char chemin[MAXN][256];
char dejaManquantes[MAXN][256];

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

bool present(char liste[][256], int nb, const char* nom)
{
    for (int i = 0; i < nb; i++)
    {
        if (memes(liste[i], nom)) return true;
    }
    return false;
}

void copier(char* dest, const char* src)
{
    int i = 0;
    while (src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

int main()
{
    int nbDemandees = 0;
    int nbDossier = 0;
    int nbChemin = 0;
    int manquantes = 0;

    if (scanf("%d", &nbDemandees) != 1) nbDemandees = 0;
    if (nbDemandees > MAXN) nbDemandees = MAXN;
    for (int i = 0; i < nbDemandees; i++)
    {
        if (scanf("%255s", demandees[i]) != 1) break;
    }

    if (scanf("%d", &nbDossier) != 1) nbDossier = 0;
    if (nbDossier > MAXN) nbDossier = MAXN;
    for (int i = 0; i < nbDossier; i++)
    {
        if (scanf("%255s", dossier[i]) != 1) break;
    }

    if (scanf("%d", &nbChemin) != 1) nbChemin = 0;
    if (nbChemin > MAXN) nbChemin = MAXN;
    for (int i = 0; i < nbChemin; i++)
    {
        if (scanf("%255s", chemin[i]) != 1) break;
    }

    for (int i = 0; i < nbDemandees; i++)
    {
        if (present(dossier, nbDossier, demandees[i]))
        {
            printf("%s DOSSIER\n", demandees[i]);
        }
        else if (present(chemin, nbChemin, demandees[i]))
        {
            printf("%s PATH\n", demandees[i]);
        }
        else
        {
            printf("%s INTROUVABLE\n", demandees[i]);
            if (!present(dejaManquantes, manquantes, demandees[i]))
            {
                copier(dejaManquantes[manquantes], demandees[i]);
                manquantes++;
            }
        }
    }

    printf("MANQUANTES %d\n", manquantes);
    if (manquantes == 0) printf("VERDICT DEMARRE\n");
    else printf("VERDICT 0xC0000135\n");
    return 0;
}
