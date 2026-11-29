#include "NKCanvas/App/NkCanvasApp.h"
#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKCanvas/Renderer/Core/NkRenderer2D.h"
#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"
#include "NKMath/NkVec.h"
#include "NKWindow/Core/NkMain.h"

using namespace nkentseu;
using namespace nkentseu::renderer;
using namespace nkentseu::math;

class AppPlat : public NkCanvasApp
{
public:
    AppPlat()
    {
        Config().title = "Chapitre 11 - exo 10 (Plat)";
        Config().width = 800;
        Config().height = 600;
    }

    void OnRender(NkRenderWindow& cible) override
    {
        NkRenderer2D& r = cible.GetRenderer2D();

        // Triangle gauche (Orange)
        r.DrawFilledTriangle(
            NkVec2f{200.f, 500.f}, 
            NkVec2f{300.f, 100.f}, 
            NkVec2f{400.f, 500.f}, 
            NkColor{220, 120, 40, 255}
        );

        // Triangle droit (Bleu)
        r.DrawFilledTriangle(
            NkVec2f{450.f, 500.f}, 
            NkVec2f{550.f, 100.f}, 
            NkVec2f{650.f, 500.f}, 
            NkColor{60, 160, 220, 255}
        );
    }
};

int nkmain(const NkEntryState& etat)
{
    return nkentseu::renderer::NkCanvasApp::Run<AppPlat>(etat);
}