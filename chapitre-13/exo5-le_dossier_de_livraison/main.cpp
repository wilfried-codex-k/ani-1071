#include <cstdio>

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
    long long taille = 0;
    bool present[4] = {false, false, false, false};
    bool exeEnDebug = false;
    const char* categories[4] = {"EXE", "DLL", "DONNEE", "MODE_EMPLOI"};

    if (scanf("%d", &n) != 1) n = 0;

    for (int i = 0; i < n; i++)
    {
        char nom[256];
        char categorie[64];
        long long octets = 0;
        int release = 1;

        if (scanf("%255s %63s %lld %d", nom, categorie, &octets, &release) != 4) break;

        taille = taille + octets;
        for (int c = 0; c < 4; c++)
        {
            if (memes(categorie, categories[c])) present[c] = true;
        }
        if (memes(categorie, "EXE") && release == 0) exeEnDebug = true;
    }

    int manquantes = 0;
    for (int c = 0; c < 4; c++)
    {
        if (!present[c])
        {
            printf("MANQUE %s\n", categories[c]);
            manquantes++;
        }
    }

    printf("TAILLE %lld\n", taille);
    printf("MANQUANTES %d\n", manquantes);

    if (manquantes > 0) printf("VERDICT INCOMPLET\n");
    else if (exeEnDebug) printf("VERDICT DEBUG\n");
    else printf("VERDICT COMPLET\n");
    return 0;
}
