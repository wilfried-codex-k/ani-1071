#include <cstdio>

const int MAXL = 200;
const int MAXC = 1000;

char niveau[MAXL][MAXC];
int longueurs[MAXL];

int main()
{
    int saut = 0;
    int hauteur = 0;

    if (scanf("%d %d", &saut, &hauteur) != 2) return 0;
    if (hauteur > MAXL) hauteur = MAXL;

    for (int l = 0; l < hauteur; l++)
    {
        if (scanf("%999s", niveau[l]) != 1)
        {
            hauteur = l;
            break;
        }
        int n = 0;
        while (niveau[l][n] != '\0') n++;
        longueurs[l] = n;
    }

    int largeur = 0;
    if (hauteur > 0) largeur = longueurs[0];

    bool malForme = false;
    for (int l = 0; l < hauteur; l++)
    {
        if (longueurs[l] != largeur)
        {
            printf("LIGNE %d LONGUEUR %d\n", l + 1, longueurs[l]);
            malForme = true;
        }
    }
    if (malForme)
    {
        printf("VERDICT MAL FORME\n");
        return 0;
    }

    int pieces = 0;
    for (int l = 0; l < hauteur; l++)
    {
        for (int c = 0; c < largeur; c++)
        {
            if (niveau[l][c] == 'o') pieces++;
        }
    }

    printf("TAILLE %d %d\n", largeur, hauteur);
    printf("PIECES %d\n", pieces);

    int trousOuverts = 0;
    int sautsPrecis = 0;
    bool tropLarge = false;

    if (hauteur >= 2)
    {
        const char* avantDerniere = niveau[hauteur - 2];
        const char* derniere = niveau[hauteur - 1];

        int c = 0;
        while (c < largeur)
        {
            if (avantDerniere[c] != '.')
            {
                c++;
                continue;
            }

            int debut = c;
            while (c < largeur && avantDerniere[c] == '.') c++;
            int fin = c - 1;

            bool ouvert = true;
            for (int k = debut; k <= fin; k++)
            {
                if (derniere[k] != '.') ouvert = false;
            }

            if (ouvert)
            {
                printf("TROU %d %d OUVERT\n", debut, fin);
                trousOuverts++;
                int largeurTrou = fin - debut + 1;
                if (largeurTrou == saut) sautsPrecis++;
                if (largeurTrou > saut) tropLarge = true;
            }
            else
            {
                printf("TROU %d %d BOUCHE\n", debut, fin);
            }
        }
    }

    printf("SAUTS PRECIS %d\n", sautsPrecis);
    if (trousOuverts == 0) printf("VERDICT SANS DANGER\n");
    else if (tropLarge) printf("VERDICT INFRANCHISSABLE\n");
    else printf("VERDICT FRANCHISSABLE\n");
    return 0;
}
