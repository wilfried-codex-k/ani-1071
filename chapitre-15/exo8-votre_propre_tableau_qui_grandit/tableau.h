#pragma once

// Tableau d'entiers qui grandit tout seul
struct Tableau {
    int* donnees = nullptr;
    int nb = 0;
    int cap = 0;
    int pas = 0;            // 0 : doublement, sinon ajout fixe
    long long copies = 0;   // elements recopies depuis la creation
    int agrandissements = 0;

    Tableau(int regle = 0) : pas(regle) {}

    // Regle des trois : constructeur de copie, affectation, destructeur
    Tableau(const Tableau& autre) { copier(autre); }

    Tableau& operator=(const Tableau& autre) {
        if (this != &autre) {
            delete[] donnees;
            copier(autre);
        }
        return *this;
    }

    ~Tableau() { delete[] donnees; }

    void copier(const Tableau& autre) {
        nb = autre.nb;
        cap = autre.cap;
        pas = autre.pas;
        agrandissements = autre.agrandissements;
        donnees = cap > 0 ? new int[cap] : nullptr;
        for (int i = 0; i < nb; i++) donnees[i] = autre.donnees[i];
        copies += nb;
    }

    void ajouter(int valeur) {
        if (nb == cap) {
            int nouvelle = pas > 0 ? cap + pas : (cap == 0 ? 1 : cap * 2);
            int* grand = new int[nouvelle];
            for (int i = 0; i < nb; i++) grand[i] = donnees[i];
            copies += nb;
            agrandissements++;
            delete[] donnees;
            donnees = grand;
            cap = nouvelle;
        }
        donnees[nb++] = valeur;
    }

    int lire(int i) const { return (i >= 0 && i < nb) ? donnees[i] : 0; }
    int taille() const { return nb; }
    int capacite() const { return cap; }
    void vider() { nb = 0; }
};
