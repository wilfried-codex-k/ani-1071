#pragma once

namespace jeu {

    struct Vec2 {
        float x, y;
    };

    enum class Intention {
        Rien,
        Monter,
        Descendre
    };

    class Partie {
    public:
        Partie();
        void Avancer(float dt, Intention gauche, Intention droite);
        
        // Accesseurs const pour que l'écran puisse lire l'état
        Vec2 PositionBalle() const { return mBalle; }
        float PositionRaquetteGauche() const { return mRaquetteG; }
        float PositionRaquetteDroite() const { return mRaquetteD; }

    private:
        Vec2 mBalle;
        Vec2 mVitesse;
        float mRaquetteG;
        float mRaquetteD;
        unsigned int mGraine; // Pour le déterminisme (même si pas utilisé ici)
    };

} // namespace jeu