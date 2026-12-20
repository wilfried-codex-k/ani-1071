#include <cstdio>

const int MAXG = 100;

char grille[MAXG][MAXG];
char copie[MAXG][MAXG];
char meilleure[MAXG][MAXG];
int largeur = 0;
int hauteur = 0;
int baseX[4];
int baseY[4];

void cellule(int i, int rotation, int* sortieX, int* sortieY)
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
    *sortieX = a;
    *sortieY = b;
}

bool collision(int rotation, int x, int y)
{
    for (int i = 0; i < 4; i++)
    {
        int a = 0;
        int b = 0;
        cellule(i, rotation, &a, &b);
        int gx = x + a;
        int gy = y + b;

        if (gx < 0 || gx >= largeur) return true;
        if (gy >= hauteur) return true;
        if (gy >= 0 && grille[gy][gx] == '#') return true;
    }
    return false;
}

int effacerLignes()
{
    int lignes = 0;
    int y = hauteur - 1;
    while (y >= 0)
    {
        bool pleine = true;
        for (int x = 0; x < largeur; x++)
        {
            if (copie[y][x] != '#') pleine = false;
        }

        if (pleine)
        {
            for (int r = y; r > 0; r--)
            {
                for (int x = 0; x < largeur; x++) copie[r][x] = copie[r - 1][x];
            }
            for (int x = 0; x < largeur; x++) copie[0][x] = '.';
            lignes++;
        }
        else
        {
            y--;
        }
    }
    return lignes;
}

int note()
{
    int trous = 0;
    int haut = hauteur;
    for (int x = 0; x < largeur; x++)
    {
        bool vu = false;
        for (int y = 0; y < hauteur; y++)
        {
            if (copie[y][x] == '#')
            {
                vu = true;
                if (y < haut) haut = y;
            }
            else if (vu)
            {
                trous++;
            }
        }
    }
    return trous + (hauteur - haut);
}

int main()
{
    char ligne[MAXG * 2];
    int n = 0;
    int totalLignes = 0;
    long long score = 0;

    if (scanf("%d %d", &largeur, &hauteur) != 2) return 0;
    if (largeur > MAXG - 1) largeur = MAXG - 1;
    if (hauteur > MAXG - 1) hauteur = MAXG - 1;

    for (int l = 0; l < hauteur; l++)
    {
        if (scanf("%199s", ligne) != 1) return 0;
        for (int c = 0; c < largeur; c++) grille[l][c] = ligne[c];
    }

    if (scanf("%d", &n) != 1) n = 0;

    for (int k = 1; k <= n; k++)
    {
        char boite[4][8];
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

        bool trouve = false;
        int meilleureNote = 0;
        int meilleureRotation = 0;
        int meilleureColonne = 0;
        int meilleuresLignes = 0;

        for (int rotation = 0; rotation < 4; rotation++)
        {
            for (int x = -3; x <= largeur - 1; x++)
            {
                int y = -4;
                if (collision(rotation, x, y)) continue;
                while (!collision(rotation, x, y + 1)) y++;

                bool dessus = false;
                for (int i = 0; i < 4; i++)
                {
                    int a = 0;
                    int b = 0;
                    cellule(i, rotation, &a, &b);
                    if (y + b < 0) dessus = true;
                }
                if (dessus) continue;

                for (int l = 0; l < hauteur; l++)
                {
                    for (int c = 0; c < largeur; c++) copie[l][c] = grille[l][c];
                }

                int colonneGauche = largeur;
                for (int i = 0; i < 4; i++)
                {
                    int a = 0;
                    int b = 0;
                    cellule(i, rotation, &a, &b);
                    copie[y + b][x + a] = '#';
                    if (x + a < colonneGauche) colonneGauche = x + a;
                }

                int lignes = effacerLignes();
                int valeur = note();

                if (!trouve || valeur < meilleureNote)
                {
                    trouve = true;
                    meilleureNote = valeur;
                    meilleureRotation = rotation;
                    meilleureColonne = colonneGauche;
                    meilleuresLignes = lignes;
                    for (int l = 0; l < hauteur; l++)
                    {
                        for (int c = 0; c < largeur; c++) meilleure[l][c] = copie[l][c];
                    }
                }
            }
        }

        if (!trouve)
        {
            printf("PIECE %d PERDU\n", k);
            break;
        }

        for (int l = 0; l < hauteur; l++)
        {
            for (int c = 0; c < largeur; c++) grille[l][c] = meilleure[l][c];
        }

        totalLignes = totalLignes + meilleuresLignes;
        if (meilleuresLignes == 1) score = score + 40;
        if (meilleuresLignes == 2) score = score + 100;
        if (meilleuresLignes == 3) score = score + 300;
        if (meilleuresLignes == 4) score = score + 1200;

        printf("PIECE %d ROTATION %d COLONNE %d LIGNES %d NOTE %d\n", k, meilleureRotation, meilleureColonne, meilleuresLignes, meilleureNote);
    }

    printf("LIGNES %d\n", totalLignes);
    printf("SCORE %lld\n", score);
    return 0;
}
