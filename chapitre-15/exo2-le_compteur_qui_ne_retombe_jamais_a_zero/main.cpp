#include <cstdio>
#include <cstring>

struct Objet {
    char nom[64];
    long long compteur;
};

int chercher(const Objet* objets, int nombre, const char* nom) {
    for (int i = 0; i < nombre; i++)
        if (strcmp(objets[i].nom, nom) == 0) return i;
    return -1;
}

void retirer(Objet& o) {
    if (o.compteur > 0) o.compteur--;
}

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    Objet* objets = new Objet[n > 0 ? n : 1];
    int nombre = 0;

    for (int g = 0; g < n; g++) {
        char geste[16], a[64], b[64];
        if (scanf("%15s %63s", geste, a) != 2) break;
        bool deux = strcmp(geste, "TIENT") == 0 || strcmp(geste, "LACHE") == 0;
        if (deux && scanf("%63s", b) != 1) break;
        int ia = chercher(objets, nombre, a);

        if (strcmp(geste, "CREER") == 0) {
            if (ia >= 0) {
                objets[ia].compteur++;
            } else {
                strcpy(objets[nombre].nom, a);
                objets[nombre].compteur = 1;
                nombre++;
            }
        } else if (deux) {
            int ib = chercher(objets, nombre, b);
            if (ia < 0 || ib < 0) continue;
            if (strcmp(geste, "TIENT") == 0) objets[ib].compteur++;
            else retirer(objets[ib]);
        } else if (ia >= 0) {
            retirer(objets[ia]);
        }
    }

    int fuites = 0;
    long long perdus = 0;
    for (int i = 0; i < nombre; i++) {
        bool fuite = objets[i].compteur > 0;
        printf("%s %lld %s\n", objets[i].nom, objets[i].compteur, fuite ? "FUITE" : "LIBERE");
        if (fuite) {
            fuites++;
            perdus += objets[i].compteur;
        }
    }
    printf("FUITES %d\n", fuites);
    printf("PERDUS %lld\n", perdus);
    delete[] objets;
    return 0;
}
