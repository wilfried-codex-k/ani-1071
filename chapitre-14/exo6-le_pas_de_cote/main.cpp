#include <cstdio>

const int MAXG = 200;

char grille[MAXG][MAXG];
int largeur = 0;
int hauteur = 0;
int baseX[4];
int baseY[4];

bool collision(int rotation, int x, int y)
{
    for (int i = 0; i < 4; i++)
    {
        int a = baseX[i];
        int b = baseY[i];
        for (int tour = 0; tour < rotation; tour++)
        {
            int nouveauA = 3 - b;
            int nouveauB = a;
            a = nouveauA;
            b = nouveauB;
        }

        int gx = x + a;
        int gy = y + b;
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
    int rotation = 0;
    int x = 0;
    int y = 0;
    int n = 0;
    int secours = 0;

    if (scanf("%d %d", &largeur, &hauteur) != 2) return 0;
    if (largeur > MAXG - 1) largeur = MAXG - 1;
    if (hauteur > MAXG - 1) hauteur = MAXG - 1;

    for (int l = 0; l < hauteur; l++)
    {
        if (scanf("%199s", ligne) != 1) return 0;
        for (int c = 0; c < largeur; c++) grille[l][c] = ligne[c];
    }

    for (int i = 0; i < 4; i++)
    {
        if (scanf("%7s", boite[i]) != 1) return 0;
    }

    int nb = 0;
    for (int cy = 0; cy < 4; cy++)
    {
        for (int cx = 0; cx < 4; cx++)
        {
            if (boite[cy][cx] == 'X' && nb < 4)
            {
                baseX[nb] = cx;
                baseY[nb] = cy;
                nb++;
            }
        }
    }

    if (scanf("%d %d %d", &rotation, &x, &y) != 3) return 0;
    rotation = rotation % 4;

    if (scanf("%d", &n) != 1) n = 0;

    for (int i = 0; i < n; i++)
    {
        char action[8];
        if (scanf("%7s", action) != 1) break;

        if (action[0] == 'R')
        {
            int nouvelle = (rotation + 1) % 4;
            if (!collision(nouvelle, x, y))
            {
                rotation = nouvelle;
                printf("R DIRECT\n");
            }
            else if (!collision(nouvelle, x - 1, y))
            {
                rotation = nouvelle;
                x = x - 1;
                secours++;
                printf("R GAUCHE\n");
            }
            else if (!collision(nouvelle, x + 1, y))
            {
                rotation = nouvelle;
                x = x + 1;
                secours++;
                printf("R DROITE\n");
            }
            else
            {
                printf("R REFUSE\n");
            }
        }
        else
        {
            int dx = 0;
            int dy = 0;
            if (action[0] == 'G') dx = -1;
            if (action[0] == 'D') dx = 1;
            if (action[0] == 'B') dy = 1;

            if (!collision(rotation, x + dx, y + dy))
            {
                x = x + dx;
                y = y + dy;
                printf("%c OK\n", action[0]);
            }
            else
            {
                printf("%c REFUSE\n", action[0]);
            }
        }
    }

    printf("ROTATION %d X %d Y %d\n", rotation, x, y);
    printf("SECOURS %d\n", secours);
    return 0;
}
