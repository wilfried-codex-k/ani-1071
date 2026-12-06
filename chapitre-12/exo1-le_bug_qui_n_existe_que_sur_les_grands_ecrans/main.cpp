#include <cstdio>

long long tours(long long depart, long long vitesse, long long terrain)
{
    if (vitesse <= 0) return 0;
    long long reste = terrain - depart;
    if (reste <= 0) return 0;
    return (reste + vitesse - 1) / vitesse;
}

int main()
{
    long long departPixels = 0;
    long long vitessePixels = 0;
    long long largeurMonde = 0;
    long long departMonde = 0;
    long long vitesseMonde = 0;
    int n = 0;
    bool pixelsConstant = true;
    bool mondeConstant = true;
    long long premierPixels = 0;
    long long premierMonde = 0;

    if (scanf("%lld %lld", &departPixels, &vitessePixels) != 2) return 0;
    if (scanf("%lld %lld %lld", &largeurMonde, &departMonde, &vitesseMonde) != 3) return 0;
    if (scanf("%d", &n) != 1) n = 0;

    for (int i = 0; i < n; i++)
    {
        long long fenetre = 0;
        if (scanf("%lld", &fenetre) != 1) break;

        long long toursPixels = tours(departPixels, vitessePixels, fenetre);
        long long toursMonde = tours(departMonde, vitesseMonde, largeurMonde);

        if (i == 0)
        {
            premierPixels = toursPixels;
            premierMonde = toursMonde;
        }
        else
        {
            if (toursPixels != premierPixels) pixelsConstant = false;
            if (toursMonde != premierMonde) mondeConstant = false;
        }

        printf("%lld %lld\n", toursPixels, toursMonde);
    }

    if (pixelsConstant) printf("PIXELS CONSTANT oui\n");
    else printf("PIXELS CONSTANT non\n");
    if (mondeConstant) printf("MONDE CONSTANT oui\n");
    else printf("MONDE CONSTANT non\n");
    return 0;
}
