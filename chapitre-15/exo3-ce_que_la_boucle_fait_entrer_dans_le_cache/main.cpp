#include <cstdio>
#include <cstring>

struct Champ {
    char nom[64];
    long long taille;
};

int main() {
    long long elements = 0, ligneCache = 0;
    int c = 0, l = 0;
    if (scanf("%lld %lld %d", &elements, &ligneCache, &c) != 3) return 0;

    Champ* champs = new Champ[c > 0 ? c : 1];
    bool* lu = new bool[c > 0 ? c : 1];
    long long element = 0;
    for (int i = 0; i < c; i++) {
        if (scanf("%63s %lld", champs[i].nom, &champs[i].taille) != 2) return 0;
        element += champs[i].taille;
    }
    if (scanf("%d", &l) != 1) return 0;
    scanf("%*[^\n]");
    scanf("%*c");

    long long totalStructure = 0, totalParallele = 0;
    static char ligne[65536];
    for (int b = 1; b <= l; b++) {
        if (fgets(ligne, sizeof(ligne), stdin) == nullptr) ligne[0] = '\0';
        for (int i = 0; i < c; i++) lu[i] = false;

        char nom[64];
        int pos = 0, avance = 0;
        while (sscanf(ligne + pos, "%63s%n", nom, &avance) == 1) {
            pos += avance;
            for (int i = 0; i < c; i++)
                if (strcmp(champs[i].nom, nom) == 0) lu[i] = true;
        }

        long long utiles = 0;
        for (int i = 0; i < c; i++)
            if (lu[i]) utiles += champs[i].taille;
        utiles *= elements;

        long long structure = elements * element;
        long long parallele = utiles;
        long long rapport = parallele == 0 ? 0 : structure * 100 / parallele;
        printf("%d %lld %lld %lld %lld\n", b, utiles, structure, parallele, rapport);
        totalStructure += structure;
        totalParallele += parallele;
    }

    printf("STRUCTURE %lld\n", totalStructure);
    printf("PARALLELE %lld\n", totalParallele);
    delete[] champs;
    delete[] lu;
    return 0;
}
