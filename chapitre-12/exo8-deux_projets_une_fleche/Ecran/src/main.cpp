#include "partie.h"
#include "NKCanvas/App/NkCanvasApp.h"
#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKCanvas/Renderer/Core/NkRenderer2D.h"
#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"
#include "NKMath/NkVec.h"
#include "NKWindow/Core/NkMain.h"
#include "NKLogger/NkLog.h"

using namespace nkentseu;
using namespace nkentseu::renderer;
using namespace nkentseu::math;

class AppJeu : public NkCanvasApp
{
public:
    jeu::Partie mPartie;

    AppJeu()
    {
        Config().title = "Chapitre 12 - exo 8 (Deux projets)";
        Config().width = 800;
        Config().height = 600;
    }

    void OnRender(NkRenderWindow& cible) override
    {
        // 1. Lire les intentions (traduction clavier -> intention)
        jeu::Intention gauche = jeu::Intention::Rien;
        jeu::Intention droite = jeu::Intention::Rien;
        
        if (NkEvents().IsKeyDown(NkKey::NK_W)) gauche = jeu::Intention::Monter;
        if (NkEvents().IsKeyDown(NkKey::NK_S)) gauche = jeu::Intention::Descendre;
        
        if (NkEvents().IsKeyDown(NkKey::NK_UP)) droite = jeu::Intention::Monter;
        if (NkEvents().IsKeyDown(NkKey::NK_DOWN)) droite = jeu::Intention::Descendre;

        // 2. Faire avancer les règles (pas de temps fixe pour l'exemple)
        float dt = 1.0f / 60.0f;
        mPartie.Avancer(dt, gauche, droite);

        // 3. Dessiner (conversion des unités du monde vers les pixels)
        NkRenderer2D& r = cible.GetRenderer2D();
        
        // On multiplie par 4 pour que le terrain de 200x120 remplisse l'écran 800x600
        float echelle = 4.0f; 

        // Dessin de la balle
        Vec2 posBalle = mPartie.PositionBalle();
        r.DrawFilledCircle(NkVec2f{posBalle.x * echelle, posBalle.y * echelle}, 5.0f, NkColor{255, 255, 255, 255}, 16);

        // Dessin des raquettes
        r.DrawFilledRect(NkRect2f{10.f * echelle, (mPartie.PositionRaquetteGauche() - 10.0f) * echelle, 10.0f, 20.0f * echelle}, NkColor{200, 200, 200, 255});
        r.DrawFilledRect(NkRect2f{790.f, (mPartie.PositionRaquetteDroite() - 10.0f) * echelle, 10.0f, 20.0f * echelle}, NkColor{200, 200, 200, 255});
    }
};

int nkmain(const NkEntryState& etat)
{
    return nkentseu::renderer::NkCanvasApp::Run<AppJeu>(etat);
}