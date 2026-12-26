#include <cstdio>
#include <cstring>

struct Bloc {
    char nom[64];
    long long appels, total;
};

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    Bloc* blocs = new Bloc[n > 0 ? n : 1];
    int nombre = 0;
    long long general = 0;

    for (int m = 0; m < n; m++) {
        char nom[64];
        long long duree = 0;
        if (scanf("%63s %lld", nom, &duree) != 2) break;
        int i = 0;
        while (i < nombre && strcmp(blocs[i].nom, nom) != 0) i++;
        if (i == nombre) {
            strcpy(blocs[i].nom, nom);
            blocs[i].appels = 0;
            blocs[i].total = 0;
            nombre++;
        }
        blocs[i].appels++;
        blocs[i].total += duree;
        general += duree;
    }

    // Tri par insertion : a egalite, l'ordre de rencontre est garde
    for (int i = 1; i < nombre; i++) {
        Bloc b = blocs[i];
        int j = i - 1;
        while (j >= 0 && blocs[j].total < b.total) {
            blocs[j + 1] = blocs[j];
            j--;
        }
        blocs[j + 1] = b;
    }

    long long tete = 0;
    for (int i = 0; i < nombre && i < 5; i++) {
        long long part = general == 0 ? 0 : blocs[i].total * 100 / general;
        printf("%s %lld %lld %lld %lld\n", blocs[i].nom, blocs[i].appels, blocs[i].total,
               blocs[i].total / blocs[i].appels, part);
        tete += blocs[i].total;
    }

    printf("TOTAL %lld\n", general);
    printf("TETE %lld\n", general == 0 ? 0 : tete * 100 / general);
    delete[] blocs;
    return 0;
}
