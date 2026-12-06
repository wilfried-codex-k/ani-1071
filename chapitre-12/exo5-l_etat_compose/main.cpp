#include <cstdio>

int main()
{
    int n = 0;
    int avancent = 0;
    int dessines = 0;
    int surlignes = 0;

    if (scanf("%d", &n) != 1) n = 0;

    for (int i = 0; i < n; i++)
    {
        char nom[64];
        int visible = 0;
        int actif = 0;
        int selectionne = 0;
        if (scanf("%63s %d %d %d", nom, &visible, &actif, &selectionne) != 4) break;

        const char* regles = "FIGE";
        const char* ecran = "IGNORE";
        const char* surbrillance = "-";

        if (actif != 0)
        {
            regles = "AVANCE";
            avancent++;
        }
        if (visible != 0)
        {
            ecran = "DESSINE";
            dessines++;
        }
        if (selectionne != 0 && visible != 0)
        {
            surbrillance = "SURLIGNE";
            surlignes++;
        }

        printf("%s %s %s %s\n", nom, regles, ecran, surbrillance);
    }

    printf("AVANCENT %d\n", avancent);
    printf("DESSINES %d\n", dessines);
    printf("SURLIGNES %d\n", surlignes);
    return 0;
}
