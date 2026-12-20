#include <cstdio>

const int MAXP = 1000;

int main()
{
    long long impulsion = 0;
    long long gravite = 0;
    int p = 0;
    long long plateformes[MAXP];
    int n = 0;

    if (scanf("%lld %lld %d", &impulsion, &gravite, &p) != 3) return 0;
    if (p > MAXP) p = MAXP;
    for (int i = 0; i < p; i++)
    {
        if (scanf("%lld", &plateformes[i]) != 1) return 0;
    }
    if (scanf("%d", &n) != 1) n = 0;

    long long hauteur = 0;
    long long vitesse = 0;
    bool pose = true;
    bool aAtterri = false;
    long long plusHaute = 0;

    int c = getchar();
    while (c == ' ' || c == '\n' || c == '\r') c = getchar();

    for (int pas = 1; pas <= n; pas++)
    {
        int touche = 0;
        if (c == '0' || c == '1') touche = c - '0';
        else break;

        if (touche == 1 && pose) vitesse = impulsion;

        vitesse = vitesse - gravite;
        long long avant = hauteur;
        hauteur = hauteur + vitesse;

        bool plateformeTrouvee = false;
        long long choisie = 0;

        if (vitesse < 0)
        {
            for (int i = 0; i < p; i++)
            {
                long long q = plateformes[i];
                if (avant >= q && hauteur <= q)
                {
                    if (!plateformeTrouvee || q > choisie)
                    {
                        plateformeTrouvee = true;
                        choisie = q;
                    }
                }
            }
        }

        if (plateformeTrouvee)
        {
            hauteur = choisie;
            vitesse = 0;
            pose = true;
            if (!aAtterri || choisie > plusHaute) plusHaute = choisie;
            aAtterri = true;
        }
        else if (hauteur <= 0)
        {
            hauteur = 0;
            vitesse = 0;
            pose = true;
        }
        else
        {
            pose = false;
        }

        if (pose) printf("%d %lld POSE\n", pas, hauteur);
        else printf("%d %lld AIR\n", pas, hauteur);

        c = getchar();
    }

    if (aAtterri) printf("PLUS HAUTE %lld\n", plusHaute);
    else printf("PLUS HAUTE AUCUNE\n");
    return 0;
}
