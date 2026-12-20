#include <cstdio>

const int MAXG = 200;

char niveau[MAXG][MAXG];
int largeur = 0;
int hauteur = 0;

bool bloque(int x, int y)
{
    if (x < 0 || x >= largeur || y < 0 || y >= hauteur) return true;
    return niveau[y][x] == '#';
}

int compterPieces()
{
    int total = 0;
    for (int l = 0; l < hauteur; l++)
    {
        for (int c = 0; c < largeur; c++)
        {
            if (niveau[l][c] == 'o') total++;
        }
    }
    return total;
}

int main()
{
    char ligne[MAXG];
    int joueurX = 0;
    int joueurY = 0;
    int n = 0;
    int restantes = 0;
    int victoire = -1;

    if (scanf("%d %d", &largeur, &hauteur) != 2) return 0;
    if (largeur > MAXG - 1) largeur = MAXG - 1;
    if (hauteur > MAXG - 1) hauteur = MAXG - 1;

    for (int l = 0; l < hauteur; l++)
    {
        if (scanf("%199s", ligne) != 1) return 0;
        for (int c = 0; c < largeur; c++)
        {
            niveau[l][c] = ligne[c];
            if (ligne[c] == 'P')
            {
                joueurX = c;
                joueurY = l;
                niveau[l][c] = '.';
            }
        }
    }

    restantes = compterPieces();
    if (restantes == 0) victoire = 0;

    if (scanf("%d", &n) != 1) n = 0;

    for (int pas = 1; pas <= n; pas++)
    {
        int dx = 0;
        int dy = 0;
        if (scanf("%d %d", &dx, &dy) != 2) break;

        if (!bloque(joueurX + dx, joueurY))
        {
            joueurX = joueurX + dx;
            if (niveau[joueurY][joueurX] == 'o')
            {
                niveau[joueurY][joueurX] = '.';
                restantes--;
            }
        }

        if (!bloque(joueurX, joueurY + dy))
        {
            joueurY = joueurY + dy;
            if (niveau[joueurY][joueurX] == 'o')
            {
                niveau[joueurY][joueurX] = '.';
                restantes--;
            }
        }

        printf("%d %d RESTE ", joueurX, joueurY);
        if (restantes == 0)
        {
            printf("AUCUNE\n");
            if (victoire < 0) victoire = pas;
        }
        else
        {
            for (int i = 0; i < restantes; i++) printf("|");
            printf("\n");
        }
    }

    if (victoire >= 0) printf("GAGNE AU PAS %d\n", victoire);
    else printf("PAS ENCORE GAGNE\n");
    return 0;
}
