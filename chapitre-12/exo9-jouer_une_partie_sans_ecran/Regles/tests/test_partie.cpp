#include <cstdio>
#include <cassert>
#include "../src/partie.h"

// On simule un système de test simple
void TestRejeu() {
    jeu::Partie partieA;
    jeu::Partie partieB;

    // On fait avancer les deux parties avec les mêmes entrées
    for (int i = 0; i < 1000; ++i) {
        jeu::Intention g = (i % 3 == 0) ? jeu::Intention::Monter : jeu::Intention::Rien;
        jeu::Intention d = (i % 5 == 0) ? jeu::Intention::Descendre : jeu::Intention::Rien;
        
        partieA.Avancer(0.016f, g, d);
        partieB.Avancer(0.016f, g, d);
    }

    // On vérifie que les deux parties ont fini au même endroit
    if (partieA.PositionBalle().x != partieB.PositionBalle().x ||
        partieA.PositionBalle().y != partieB.PositionBalle().y) {
        printf("ECHEC : Les deux parties ont diverge !\n");
        assert(false);
    }

    printf("SUCCES : Les deux parties sont identiques (deterministe).\n");
}

int main() {
    printf("Lancement des tests...\n");
    TestRejeu();
    return 0;
}