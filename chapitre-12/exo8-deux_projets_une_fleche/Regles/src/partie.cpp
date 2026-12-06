#include "NKCanvas/App/NkCanvasApp.h"
#include "partie.h"


namespace jeu {

    Partie::Partie() {
        mBalle = {100.0f, 60.0f}; // Centre d'un terrain de 200x120
        mVitesse = {-50.0f, 20.0f};
        mRaquetteG = 60.0f;
        mRaquetteD = 60.0f;
        mGraine = 1u;
    }

    void Partie::Avancer(float dt, Intention gauche, Intention droite) {
        // 1. Déplacer les raquettes
        float vitesseRaquette = 80.0f;
        if (gauche == Intention::Monter) mRaquetteG += vitesseRaquette * dt;
        if (gauche == Intention::Descendre) mRaquetteG -= vitesseRaquette * dt;
        if (droite == Intention::Monter) mRaquetteD += vitesseRaquette * dt;
        if (droite == Intention::Descendre) mRaquetteD -= vitesseRaquette * dt;

        // 2. Déplacer la balle
        mBalle.x += mVitesse.x * dt;
        mBalle.y += mVitesse.y * dt;

        // 3. Collisions avec les bords haut et bas
        if (mBalle.y < 0.0f) { mBalle.y = 0.0f; mVitesse.y = -mVitesse.y; }
        if (mBalle.y > 120.0f) { mBalle.y = 120.0f; mVitesse.y = -mVitesse.y; }

        // 4. Collisions avec les raquettes (simplifiées pour l'exemple)
        if (mBalle.x < 10.0f && mBalle.y > mRaquetteG - 10.0f && mBalle.y < mRaquetteG + 10.0f) {
            mVitesse.x = -mVitesse.x;
        }
        if (mBalle.x > 190.0f && mBalle.y > mRaquetteD - 10.0f && mBalle.y < mRaquetteD + 10.0f) {
            mVitesse.x = -mVitesse.x;
        }
    }

} // namespace jeu