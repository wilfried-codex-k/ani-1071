#include <cstdio>

const int MAXG = 200;

char grille[MAXG][MAXG];
char sortie[MAXG][MAXG];
int largeur = 0;
int hauteur = 0;
int celluleX[4];
int celluleY[4];

bool collision(int x, int y)
{
    for (int i = 0; i < 4; i++)
    {
        int gx = x + celluleX[i];
        int gy = y + celluleY[i];

        if (gx < 0 || gx >= largeur) return true;
        if (gy >= hauteur) return true;
        if (gy >= 0 && grille[gy][gx] == '#') return true;
    }
    return false;
}

int main()
{
    char ligne[MAXG];
    char boite[4][8];
    int rotations = 0;
    int x = 0;
    int y = 0;

    if (scanf("%d %d", &largeur, &hauteur) != 2) return 0;
    if (largeur > MAXG - 1) largeur = MAXG - 1;
    if (hauteur > MAXG - 1) hauteur = MAXG - 1;

    for (int ligneGrille = 0; ligneGrille < hauteur; ligneGrille++)
    {
        if (scanf("%199s", ligne) != 1) return 0;
        for (int c = 0; c < largeur; c++) grille[ligneGrille][c] = ligne[c];
    }

    for (int i = 0; i < 4; i++)
    {
        if (scanf("%7s", boite[i]) != 1) return 0;
    }
    if (scanf("%d %d %d", &rotations, &x, &y) != 3) return 0;

    int nb = 0;
    for (int cy = 0; cy < 4; cy++)
    {
        for (int cx = 0; cx < 4; cx++)
        {
            if (boite[cy][cx] == 'X' && nb < 4)
            {
                celluleX[nb] = cx;
                celluleY[nb] = cy;
                nb++;
            }
        }
    }

    for (int tour = 0; tour < rotations % 4; tour++)
    {
        for (int i = 0; i < 4; i++)
        {
            int nouveauX = 3 - celluleY[i];
            int nouveauY = celluleX[i];
            celluleX[i] = nouveauX;
            celluleY[i] = nouveauY;
        }
    }

    if (collision(x, y))
    {
        printf("COLLISION\n");
        return 0;
    }

    int descente = 0;
    while (!collision(x, y + descente + 1)) descente++;

    for (int ligneGrille = 0; ligneGrille < hauteur; ligneGrille++)
    {
        for (int c = 0; c < largeur; c++) sortie[ligneGrille][c] = grille[ligneGrille][c];
    }

    for (int i = 0; i < 4; i++)
    {
        int gx = x + celluleX[i];
        int gy = y + descente + celluleY[i];
        if (gy >= 0 && gy < hauteur) sortie[gy][gx] = '+';
    }
    for (int i = 0; i < 4; i++)
    {
        int gx = x + celluleX[i];
        int gy = y + celluleY[i];
        if (gy >= 0 && gy < hauteur) sortie[gy][gx] = '@';
    }

    printf("DESCENTE %d\n", descente);
    for (int ligneGrille = 0; ligneGrille < hauteur; ligneGrille++)
    {
        for (int c = 0; c < largeur; c++) printf("%c", sortie[ligneGrille][c]);
        printf("\n");
    }
    return 0;
}
