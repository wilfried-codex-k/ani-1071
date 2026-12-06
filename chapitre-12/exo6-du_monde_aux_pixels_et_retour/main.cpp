#include <cstdio>

int main()
{
    long long largeurMonde = 0;
    long long largeurEcran = 0;
    int n = 0;
    int exacts = 0;
    long long ecartMax = 0;

    if (scanf("%lld %lld", &largeurMonde, &largeurEcran) != 2) return 0;
    if (scanf("%d", &n) != 1) n = 0;

    for (int i = 0; i < n; i++)
    {
        long long point = 0;
        if (scanf("%lld", &point) != 1) break;

        long long pixel = 0;
        long long retour = 0;

        if (largeurMonde != 0 && largeurEcran != 0) pixel = point * largeurEcran / largeurMonde;
        if (largeurEcran != 0) retour = pixel * largeurMonde / largeurEcran;

        long long ecart = point - retour;
        if (ecart < 0) ecart = -ecart;

        if (ecart == 0) exacts++;
        if (ecart > ecartMax) ecartMax = ecart;

        printf("%lld %lld %lld\n", pixel, retour, ecart);
    }

    printf("EXACTS %d\n", exacts);
    printf("ECART MAX %lld\n", ecartMax);
    return 0;
}
