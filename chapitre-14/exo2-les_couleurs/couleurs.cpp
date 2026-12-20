#include <cstdio>

const int MAXG = 200;

char grille[MAXG][MAXG];
char formes[7] = {'I', 'O', 'T', 'S', 'Z', 'J', 'L'};
char symboles[7];

char symbolePour(char lettre)
{
    for (int i = 0; i < 7; i++)
    {
        if (formes[i] == lettre) return symboles[i];
    }
    return lettre;
}

int main()
{
    int largeur = 0;
    int hauteur = 0;
    char ligne[MAXG];
    int cases = 0;

    if (scanf("%d %d", &largeur, &hauteur) != 2) return 0;
    if (largeur > MAXG - 1) largeur = MAXG - 1;
    if (hauteur > MAXG - 1) hauteur = MAXG - 1;

    for (int l = 0; l < hauteur; l++)
    {
        if (scanf("%199s", ligne) != 1) return 0;
        for (int c = 0; c < largeur; c++) grille[l][c] = ligne[c];
    }

    for (int i = 0; i < 7; i++)
    {
        char forme = '.';
        char symbole = '.';
        if (scanf(" %c %c", &forme, &symbole) != 2) return 0;
        for (int k = 0; k < 7; k++)
        {
            if (formes[k] == forme) symboles[k] = symbole;
        }
    }

    for (int l = 0; l < hauteur; l++)
    {
        for (int c = 0; c < largeur; c++)
        {
            char contenu = grille[l][c];
            if (contenu == '.')
            {
                printf(".");
            }
            else
            {
                printf("%c", symbolePour(contenu));
                cases++;
            }
        }
        printf("\n");
    }

    printf("CASES %d\n", cases);
    return 0;
}
