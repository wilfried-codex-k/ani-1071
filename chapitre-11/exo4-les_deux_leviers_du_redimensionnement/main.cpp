#include <cstdio>

bool memes(const char* a, const char* b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

int main()
{
    long long fenetreL = 0;
    long long fenetreH = 0;
    long long dessinL = 0;
    long long dessinH = 0;
    int n = 0;
    long long totalVides = 0;

    if (scanf("%lld %lld", &fenetreL, &fenetreH) != 2) return 0;
    if (scanf("%lld %lld", &dessinL, &dessinH) != 2) return 0;
    if (scanf("%d", &n) != 1) n = 0;

    for (int i = 0; i < n; i++)
    {
        char nom[64];
        if (scanf("%63s", nom) != 1) break;

        long long x = 0;
        long long y = 0;
        long long l = 0;
        long long h = 0;

        if (memes(nom, "ETIRER"))
        {
            l = fenetreL;
            h = fenetreH;
        }
        else if (memes(nom, "BANDES"))
        {
            long long echelle = 0;
            if (dessinL > 0 && dessinH > 0)
            {
                long long echelleL = fenetreL * 1000 / dessinL;
                long long echelleH = fenetreH * 1000 / dessinH;
                echelle = echelleL;
                if (echelleH < echelleL) echelle = echelleH;
            }
            l = dessinL * echelle / 1000;
            h = dessinH * echelle / 1000;
            x = (fenetreL - l) / 2;
            y = (fenetreH - h) / 2;
        }
        else if (memes(nom, "FIXE"))
        {
            l = dessinL;
            h = dessinH;
            x = (fenetreL - l) / 2;
            y = (fenetreH - h) / 2;
        }

        long long vides = fenetreL * fenetreH - l * h;
        if (vides < 0) vides = 0;
        totalVides = totalVides + vides;

        printf("%s %lld %lld %lld %lld %lld\n", nom, x, y, l, h, vides);
    }

    printf("TOTAL VIDES %lld\n", totalVides);
    return 0;
}
