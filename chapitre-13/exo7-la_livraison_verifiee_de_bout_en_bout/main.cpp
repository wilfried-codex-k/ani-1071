#include <cstdio>

const int MAXN = 2000;

char noms[MAXN][256];
char categories[MAXN][64];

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

bool dansDossier(int nb, const char* nom)
{
    for (int i = 0; i < nb; i++)
    {
        if (memes(noms[i], nom)) return true;
    }
    return false;
}

int main()
{
    char repertoire[512];
    int pathContientCompilateur = 0;
    int nbFichiers = 0;
    int nbBibliotheques = 0;
    int nbRessources = 0;
    int bibliothequesIntrouvables = 0;
    int ressourcesIntrouvables = 0;
    bool present[4] = {false, false, false, false};
    const char* nomsCategories[4] = {"EXE", "DLL", "DONNEE", "MODE_EMPLOI"};

    if (scanf("%511s %d", repertoire, &pathContientCompilateur) != 2) return 0;

    if (scanf("%d", &nbFichiers) != 1) nbFichiers = 0;
    if (nbFichiers > MAXN) nbFichiers = MAXN;
    for (int i = 0; i < nbFichiers; i++)
    {
        if (scanf("%255s %63s", noms[i], categories[i]) != 2)
        {
            nbFichiers = i;
            break;
        }
        for (int c = 0; c < 4; c++)
        {
            if (memes(categories[i], nomsCategories[c])) present[c] = true;
        }
    }

    int categoriesManquantes = 0;
    for (int c = 0; c < 4; c++)
    {
        if (!present[c]) categoriesManquantes++;
    }

    if (scanf("%d", &nbBibliotheques) != 1) nbBibliotheques = 0;
    for (int i = 0; i < nbBibliotheques; i++)
    {
        char nom[256];
        if (scanf("%255s", nom) != 1) break;
        if (pathContientCompilateur == 0 && !dansDossier(nbFichiers, nom)) bibliothequesIntrouvables++;
    }

    if (scanf("%d", &nbRessources) != 1) nbRessources = 0;
    for (int i = 0; i < nbRessources; i++)
    {
        char chemin[256];
        if (scanf("%255s", chemin) != 1) break;
        if (!dansDossier(nbFichiers, chemin)) ressourcesIntrouvables++;
    }

    printf("CATEGORIES %d\n", categoriesManquantes);
    printf("BIBLIOTHEQUES %d\n", bibliothequesIntrouvables);
    printf("RESSOURCES %d\n", ressourcesIntrouvables);

    if (categoriesManquantes > 0) printf("VERDICT CATEGORIES\n");
    else if (bibliothequesIntrouvables > 0) printf("VERDICT BIBLIOTHEQUES\n");
    else if (ressourcesIntrouvables > 0) printf("VERDICT RESSOURCES\n");
    else printf("VERDICT LIVRABLE\n");
    return 0;
}
