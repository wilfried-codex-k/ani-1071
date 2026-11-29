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

class AppRedimensionnement : public NkCanvasApp
{
public:
    int politique = 0;
    int lastWidth = 0;
    int lastHeight = 0;

    AppRedimensionnement()
    {
        Config().title = "Chapitre 11 - exo 9";
        Config().width = 800;
        Config().height = 600;
    }

    bool OnKeyPress(const NkKeyPressEvent& e) override
    {
        if (e.GetKey() == NkKey::NK_SPACE) {
            politique = (politique + 1) % 3;
            lastWidth = 0; // Force le log au prochain rendu
            return true;
        }
        return false;
    }

    void OnRender(NkRenderWindow& cible) override
    {
        // On récupère la VRAIE taille de la fenêtre
        int winL = (int)cible.GetSize().x;
        int winH = (int)cible.GetSize().y;

        float refL = 400.f;
        float refH = 300.f;
        float vpX = 0.f, vpY = 0.f, vpL = (float)winL, vpH = (float)winH;

        if (politique == 1) { // BANDES
            float echelleX = (float)winL / refL;
            float echelleY = (float)winH / refH;
            float echelle = (echelleX < echelleY) ? echelleX : echelleY;
            vpL = refL * echelle;
            vpH = refH * echelle;
            vpX = (winL - vpL) / 2.f;
            vpY = (winH - vpH) / 2.f;
        } else if (politique == 2) { // FIXE
            vpL = refL;
            vpH = refH;
            vpX = (winL - vpL) / 2.f;
            vpY = (winH - vpH) / 2.f;
        }

        // --- LOG DES VALEURS REELLES ---
        if (winL != lastWidth || winH != lastHeight) {
            const char* noms[] = {"etirer", "bandes", "fixe"};
            logger.Info("{0}, fenetre {1}x{2}, viewport : {3} {4} {5} {6}",
                noms[politique], winL, winH, (int)vpX, (int)vpY, (int)vpL, (int)vpH);
            lastWidth = winL;
            lastHeight = winH;
        }

        NkRenderer2D& r = cible.GetRenderer2D();

        // Cercle et damier dans le viewport
        r.DrawFilledCircle(NkVec2f{vpX + vpL/2, vpY + vpH/2}, vpL/4, NkColor{220, 60, 60, 255}, 48);
        for (int y = 0; y < 6; y++) {
            for (int x = 0; x < 8; x++) {
                if ((x + y) % 2 == 0) {
                    float cw = vpL / 8.f;
                    float ch = vpH / 6.f;
                    r.DrawFilledRect(NkRect2f{vpX + x*cw, vpY + y*ch, cw, ch}, NkColor{60, 160, 220, 255});
                }
            }
        }
    }
};

int nkmain(const NkEntryState& etat)
{
    return nkentseu::renderer::NkCanvasApp::Run<AppRedimensionnement>(etat);
}