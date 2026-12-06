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

class AppExo10 : public NkCanvasApp
{
public:
    jeu::Partie mPartie;
    int mTours = 0;
    bool mFini = false;

    AppExo10()
    {
        Config().title = "Chapitre 12 - exo 10";
        Config().width = 1920;  // <-- MODIFIE ICI POUR LE TEST 1
        Config().height = 1080;
    }

    void OnRender(NkRenderWindow& cible) override
    {
        if (!mFini) {
            // On simule 500 tours avec des entrées fixes (scriptées)
            for (int i = 0; i < 500; ++i) {
                jeu::Intention g = (i % 3 == 0) ? jeu::Intention::Monter : jeu::Intention::Rien;
                jeu::Intention d = (i % 5 == 0) ? jeu::Intention::Descendre : jeu::Intention::Rien;
                mPartie.Avancer(0.016f, g, d);
                mTours++;
            }
            mFini = true;

            // On affiche le résultat dans le journal
            logger.Info("Partie terminee en {0} tours", mTours);
            logger.Info("Etat final : Balle({0}, {1}) Raquettes({2}, {3})", 
                mPartie.PositionBalle().x, mPartie.PositionBalle().y,
                mPartie.PositionRaquetteGauche(), mPartie.PositionRaquetteDroite());

            // ON MET LE RESULTAT DANS LE TITRE DE LA FENETRE
            char buffer[256];
            sprintf(buffer, "Tours: %d | Balle: (%.1f, %.1f)", mTours, mPartie.PositionBalle().x, mPartie.PositionBalle().y);
            Config().title = buffer;
            Window().SetTitle(buffer); 
        }

        // Dessin simple
        NkRenderer2D& r = cible.GetRenderer2D();
        r.DrawFilledCircle(NkVec2f{mPartie.PositionBalle().x * 4.0f, mPartie.PositionBalle().y * 4.0f}, 10.f, NkColor{255, 0, 0, 255}, 16);
    }
};

int nkmain(const NkEntryState& etat)
{
    return nkentseu::renderer::NkCanvasApp::Run<AppExo10>(etat);
}