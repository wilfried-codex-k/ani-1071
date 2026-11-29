#include "NKWindow/Core/NkWindow.h"
#include "NKWindow/Core/NkWindowConfig.h"
#include "NKCanvas/NkRenderWindow.h"
#include "NKWindow/NKMain.h"
#include "NKLogger/NkLog.h"

using namespace nkentseu;

class AppPremiereImage : public NkCanvasApp
{
public:
    // LA CONFIGURATION EST DANS LE CONSTRUCTEUR (C'est correct)
    AppPremiereImage()
    {
        Config().title = "Chapitre 11 - exo 8 (Correct)";
        Config().width = 800;
        Config().height = 600;
    }

    void OnRender(NkRenderWindow& cible) override
    {
        NkRenderer2D& r = cible.GetRenderer2D();

        r.DrawFilledCircle(math::NkVec2f{200.f, 300.f}, 60.f, NkColor2D{220, 60, 60, 255}, 48);
        r.DrawFilledRect(NkRect2f{350.f, 240.f, 160.f, 120.f}, NkColor2D{60, 160, 220, 255});
        r.DrawLine(math::NkVec2f{50.f, 50.f}, math::NkVec2f{750.f, 550.f}, NkColor2D{240, 240, 240, 255}, 3.f);
    }
};

int nkmain(const NkEntryState& etat)
{
    (void)etat;
    AppPremiereImage app;
    return app.Run();
}