#include <cstdio>

const int MAXF = 2000;

char existants[MAXF][512];
char complet[512];
char completExe[512];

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

int longueur(const char* s)
{
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

void assembler(char* sortie, const char* dossier, const char* relatif)
{
    int fin = longueur(dossier);
    while (fin > 0 && dossier[fin - 1] == '/') fin--;

    int pos = 0;
    for (int i = 0; i < fin && pos < 500; i++)
    {
        sortie[pos] = dossier[i];
        pos++;
    }
    sortie[pos] = '/';
    pos++;

    int debut = 0;
    while (relatif[debut] == '/') debut++;
    for (int i = debut; relatif[i] != '\0' && pos < 510; i++)
    {
        sortie[pos] = relatif[i];
        pos++;
    }
    sortie[pos] = '\0';
}

bool existe(int nb, const char* chemin)
{
    for (int i = 0; i < nb; i++)
    {
        if (memes(existants[i], chemin)) return true;
    }
    return false;
}

int main()
{
    char courant[512];
    char dossierExe[512];
    int nbExistants = 0;
    int nbRessources = 0;
    int trouves = 0;
    int trouvesExe = 0;

    if (scanf("%511s", courant) != 1) return 0;
    if (scanf("%511s", dossierExe) != 1) return 0;

    if (scanf("%d", &nbExistants) != 1) nbExistants = 0;
    if (nbExistants > MAXF) nbExistants = MAXF;
    for (int i = 0; i < nbExistants; i++)
    {
        if (scanf("%511s", existants[i]) != 1) break;
    }

    if (scanf("%d", &nbRessources) != 1) nbRessources = 0;

    for (int i = 0; i < nbRessources; i++)
    {
        char relatif[512];
        if (scanf("%511s", relatif) != 1) break;

        assembler(complet, courant, relatif);
        assembler(completExe, dossierExe, relatif);

        if (existe(nbExistants, complet))
        {
            printf("%s TROUVE\n", complet);
            trouves++;
        }
        else
        {
            printf("%s ABSENT\n", complet);
        }

        if (existe(nbExistants, completExe)) trouvesExe++;
    }

    printf("TROUVES %d\n", trouves);
    printf("ABSENTS %d\n", trouvesExe);
    return 0;
}
