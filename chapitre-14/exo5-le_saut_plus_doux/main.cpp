#include <cstdio>

int main()
{
    long long impulsion = 0;
    long long gravite = 0;
    int n = 0;
    long long meilleureHauteur = -1;
    char meilleurNom[64];
    bool aUnMeilleur = false;

    if (scanf("%lld %lld %d", &impulsion, &gravite, &n) != 3) return 0;

    for (int s = 0; s < n; s++)
    {
        char nom[64];
        if (scanf("%63s", nom) != 1) break;

        long long hauteur = 0;
        long long vitesse = 0;
        bool pose = true;
        long long maximum = 0;
        int sauts = 0;

        int c = getchar();
        while (c == ' ') c = getchar();
        while (c == '0' || c == '1')
        {
            bool enfoncee = (c == '1');

            if (enfoncee && pose)
            {
                vitesse = impulsion;
                sauts++;
            }
            else if (!enfoncee && vitesse > 0)
            {
                vitesse = vitesse / 2;
            }

            vitesse = vitesse - gravite;
            hauteur = hauteur + vitesse;

            if (hauteur <= 0)
            {
                hauteur = 0;
                vitesse = 0;
                pose = true;
            }
            else
            {
                pose = false;
            }

            if (hauteur > maximum) maximum = hauteur;
            c = getchar();
        }

        printf("%s HAUTEUR %lld SAUTS %d\n", nom, maximum, sauts);

        if (!aUnMeilleur || maximum > meilleureHauteur)
        {
            int i = 0;
            while (nom[i] != '\0')
            {
                meilleurNom[i] = nom[i];
                i++;
            }
            meilleurNom[i] = '\0';
            meilleureHauteur = maximum;
            aUnMeilleur = true;
        }
    }

    if (aUnMeilleur) printf("PLUS HAUT %s\n", meilleurNom);
    else printf("PLUS HAUT AUCUN\n");
    return 0;
}
