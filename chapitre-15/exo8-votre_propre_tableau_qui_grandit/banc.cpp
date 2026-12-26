#include <cstdio>
#include "tableau.h"

void mesurer(FILE* f, const char* nom, int regle) {
    Tableau t(regle);
    // Capacite initiale de un
    t.cap = 1;
    t.donnees = new int[1];
    for (int i = 0; i < 10000; i++) t.ajouter(i);
    fprintf(f, "regle : %s, insertions : %d, agrandissements : %d, copies : %lld\n",
            nom, t.taille(), t.agrandissements, t.copies);
}

int main() {
    // Verification des cinq operations et de la copie
    Tableau a;
    a.ajouter(5);
    a.ajouter(7);
    Tableau b = a;
    Tableau c;
    c = a;
    a.vider();
    printf("lire : %d %d\n", b.lire(0), c.lire(1));
    printf("taille : %d %d\n", a.taille(), b.taille());
    printf("capacite : %d\n", b.capacite());

    FILE* f = fopen("mesures.txt", "w");
    if (f == nullptr) return 1;
    mesurer(f, "double", 0);
    mesurer(f, "pas de 10", 10);
    fclose(f);
    return 0;
}
