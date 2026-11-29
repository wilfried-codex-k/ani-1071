#include "NKCanvas/App/NkCanvasApp.h"
#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKCanvas/Renderer/Core/NkRenderer2D.h"
#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"
#include "NKMath/NkVec.h"
#include "NKWindow/Core/NkMain.h" // <-- INDISPENSABLE pour le point d'entrée

using namespace nkentseu;
using namespace nkentseu::renderer;
using namespace nkentseu::math;

class AppPremiereImage : public NkCanvasApp
{
public:
    AppPremiereImage()
    {
        Config().title = "Chapitre 11 - exo 8 (Correct)";
        Config().width = 800;
        Config().height = 600;
    }

    void OnRender(NkRenderWindow& cible) override
    {
        NkRenderer2D& r = cible.GetRenderer2D();

        r.DrawFilledCircle(NkVec2f{200.f, 300.f}, 60.f, NkColor{220, 60, 60, 255}, 48);
        r.DrawFilledRect(NkRect2f{350.f, 240.f, 160.f, 120.f}, NkColor{60, 160, 220, 255});
        r.DrawLine(NkVec2f{50.f, 50.f}, NkVec2f{750.f, 550.f}, NkColor{240, 240, 240, 255}, 3.f);
        // Le rectangle à deux coins (bug)
        r.DrawFilledRect(NkRect2f{100.f, 450.f, 300.f, 520.f}, NkColor{240, 200, 60, 255});
    }
};

// LA CORRECTION : On utilise nkmain (qui est géré par NKMain.h)
// et on appelle Run avec un seul argument (l'état)
int nkmain(const NkEntryState& etat)
{
    return nkentseu::renderer::NkCanvasApp::Run<AppPremiereImage>(etat);
}