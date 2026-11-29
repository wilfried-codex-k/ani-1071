#include "NKCanvas/App/NkCanvasApp.h"
#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKCanvas/Renderer/Core/NkRenderer2D.h"
#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"
#include "NKMath/NkVec.h"
#include "NKWindow/Core/NkMain.h"
#include "NKLogger/NkLog.h"
#include "NKTime/NkClock.h"
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::renderer;
using namespace nkentseu::math;

class AppExo10 : public NkCanvasApp
{
public:
    bool mesuresFaites = false;

    AppExo10()
    {
        Config().title = "Chapitre 11 - exo 10 (Mesures)";
        Config().width = 800;
        Config().height = 600;
    }

    void OnRender(NkRenderWindow& cible) override
    {
        if (!mesuresFaites) {
            MesurerRemplissage(320, 240);
            MesurerRemplissage(640, 480);
            mesuresFaites = true;
        }

        NkRenderer2D& r = cible.GetRenderer2D();

        for (int y = 100; y <= 500; y += 5) {
            float t = (y - 100) / 400.0f;
            float w = 100 * t;
            
            int lum = (int)(255 - (t * 205));
            NkColor c1{(uint8)(220 * lum / 255), (uint8)(120 * lum / 255), (uint8)(40 * lum / 255), 255};
            r.DrawFilledRect(NkRect2f{300.f - w, (float)y, w * 2, 5.f}, c1);

            int lum2 = (int)(t * 255);
            NkColor c2{(uint8)(60 * lum2 / 255), (uint8)(160 * lum2 / 255), (uint8)(220 * lum2 / 255), 255};
            r.DrawFilledRect(NkRect2f{550.f - w, (float)y, w * 2, 5.f}, c2);
        }
    }

    void MesurerRemplissage(int w, int h) {
        NkClock chrono;
        
        // On ouvre un fichier pour écrire les résultats
        FILE* f = fopen("mesures.txt", "a");
        
        for (int essai = 1; essai <= 3; essai++) {
            chrono.Reset();
            
            volatile long long total = 0;
            for (int y = 0; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    total += (x * y);
                }
            }
            
            double t = chrono.Tick().delta * 1000000.0; // en microsecondes
            
            // On écrit dans le journal ET dans le fichier
            logger.Info("{0}x{1}, essai {2} : {3} us", w, h, essai, (int)t);
            if (f) {
                fprintf(f, "%dx%d, essai %d : %d us\n", w, h, essai, (int)t);
            }
        }
        
        if (f) fclose(f);
    }
};

int nkmain(const NkEntryState& etat)
{
    return nkentseu::renderer::NkCanvasApp::Run<AppExo10>(etat);
}