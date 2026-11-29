#include "NKWindow/NKMain.h"
#include "NKWindow/Core/NkWindow.h"
#include "NKWindow/Core/NkWindowConfig.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKEvent/NkKeyboardEvent.h"
#include "NKEvent/NkEventSystem.h"
#include "NKTime/NkClock.h"
#include "NKLogger/NkLog.h"
#include <cstdio>

using namespace nkentseu;

int nkmain(const NkEntryState &etat) {
    NkWindowConfig config;
    config.title = "Chapitre 10 - exo9 : Les trois hauteurs";
    config.width = 800;
    config.height = 600;

    NkWindow fenetre(config);
    if (!fenetre.IsValid()) return 1;

    bool continuer = true;
    NkEventSystem &evenements = NkEvents();

    int modeActuel = 0;
    const char* nomsModes[] = {"Par Evenement", "Par Etat", "Par Axe"};

    bool flecheGaucheEnfoncee = false;
    bool flecheDroiteEnfoncee = false;
    
    double positionX = 400.0;
    double distanceParcourue = 0.0;
    double tempsEcoule = 0.0;

    evenements.AddEventCallback<NkWindowCloseEvent>([&](NkWindowCloseEvent *) {
        continuer = false;
    });

    evenements.AddEventCallback<NkKeyPressEvent>([&](NkKeyPressEvent *e) {
        if (e->GetKey() == NkKey::NK_SPACE) {
            modeActuel = (modeActuel + 1) % 3;
            positionX = 400.0;
            distanceParcourue = 0.0;
            tempsEcoule = 0.0;
        }
        
        if (e->GetKey() == NkKey::NK_LEFT) flecheGaucheEnfoncee = true;
        if (e->GetKey() == NkKey::NK_RIGHT) flecheDroiteEnfoncee = true;

        if (modeActuel == 0) {
            if (e->GetKey() == NkKey::NK_RIGHT) {
                positionX += 5.0;
                distanceParcourue += 5.0;
            }
            if (e->GetKey() == NkKey::NK_LEFT) {
                positionX -= 5.0;
                distanceParcourue += 5.0;
            }
        }
    });

    evenements.AddEventCallback<NkKeyReleaseEvent>([&](NkKeyReleaseEvent *e) {
        if (e->GetKey() == NkKey::NK_LEFT) flecheGaucheEnfoncee = false;
        if (e->GetKey() == NkKey::NK_RIGHT) flecheDroiteEnfoncee = false;
    });

    NkClock chrono;
    
    while (continuer && fenetre.IsOpen()) {
        evenements.PollEvents();
        
        double dt = chrono.Tick().delta;
        tempsEcoule += dt;

        if (modeActuel == 1) {
            double vitesse = 100.0;
            if (flecheDroiteEnfoncee) {
                positionX += vitesse * dt;
                distanceParcourue += vitesse * dt;
            }
            if (flecheGaucheEnfoncee) {
                positionX -= vitesse * dt;
                distanceParcourue += vitesse * dt;
            }
        } 
        else if (modeActuel == 2) {
            int axe = (flecheDroiteEnfoncee ? 1 : 0) - (flecheGaucheEnfoncee ? 1 : 0);
            double vitesse = 100.0;
            positionX += axe * vitesse * dt;
            distanceParcourue += (axe != 0) ? (vitesse * dt) : 0;
        }

        // --- AFFICHAGE DANS LE TITRE DE LA FENETRE ---
        // On met a jour le titre pour voir ce qui se passe en direct
        char nouveauTitre[256];
        sprintf(nouveauTitre, "Mode: %s | Temps: %.1fs | Distance: %d px", 
                nomsModes[modeActuel], tempsEcoule, (int)distanceParcourue);
        fenetre.SetTitle(nouveauTitre);

        NkClock::Sleep(10LL);
    }

    fenetre.Close();
    return 0;
}