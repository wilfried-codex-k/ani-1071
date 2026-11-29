#include "NKCanvas/App/NkCanvasApp.h"
#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKCanvas/Renderer/Core/NkRenderer2D.h"
#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"
#include "NKMath/NkVec.h"
#include "NKWindow/Core/NkMain.h"

using namespace nkentseu;
using namespace nkentseu::renderer;
using namespace nkentseu::math;

class AppEclaire : public NkCanvasApp
{
public:
    AppEclaire()
    {
        Config().title = "Chapitre 11 - exo 10 (Eclaire)";
        Config().width = 800;
        Config().height = 600;
    }

    void OnRender(NkRenderWindow& cible) override
    {
        NkRenderer2D& r = cible.GetRenderer2D();

        // --- TRIANGLE GAUCHE (Orange, lumière normale) ---
        for (int y = 100; y <= 500; y += 5) {
            float t = (y - 100) / 400.0f;
            float w = 100 * t;
            
            // Plus on est en haut (t=0), plus c'est clair
            int lum = (int)(255 - (t * 205));
            NkColor c{(uint8)(220 * lum / 255), (uint8)(120 * lum / 255), (uint8)(40 * lum / 255), 255};
            
            r.DrawFilledRect(NkRect2f{300.f - w, (float)y, w * 2, 5.f}, c);
        }

        // --- TRIANGLE DROIT (Bleu, avec le BUG) ---
        for (int y = 100; y <= 500; y += 5) {
            float t = (y - 100) / 400.0f;
            float w = 100 * t;
            
            // BUG : La lumière négative devient énorme (claire)
            int lum = (int)(t * 255); 
            NkColor c{(uint8)(60 * lum / 255), (uint8)(160 * lum / 255), (uint8)(220 * lum / 255), 255};
            
            r.DrawFilledRect(NkRect2f{550.f - w, (float)y, w * 2, 5.f}, c);
        }
    }
};

int nkmain(const NkEntryState& etat)
{
    return nkentseu::renderer::NkCanvasApp::Run<AppEclaire>(etat);
}