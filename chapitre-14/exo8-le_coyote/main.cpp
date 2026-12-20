#include <cstdio>

int main()
{
    int delai = 0;
    int duree = 0;
    int n = 0;
    int coyote = 0;
    int volRestant = 0;
    int sauts = 0;
    int refus = 0;

    if (scanf("%d %d %d", &delai, &duree, &n) != 3) return 0;

    for (int pas = 1; pas <= n; pas++)
    {
        char dessous = 'V';
        int touche = 0;
        if (scanf(" %c %d", &dessous, &touche) != 2) break;

        if (volRestant > 0)
        {
            volRestant--;
            printf("%d VOL\n", pas);
            continue;
        }

        bool auSol = (dessous == 'S');
        if (auSol)
        {
            coyote = delai;
        }
        else
        {
            if (coyote > 0) coyote--;
        }

        if (touche == 1 && (auSol || coyote > 0))
        {
            coyote = 0;
            volRestant = duree;
            sauts++;
            printf("%d SAUTE\n", pas);
        }
        else if (touche == 1)
        {
            refus++;
            printf("%d REFUSE\n", pas);
        }
        else if (auSol)
        {
            printf("%d SOL\n", pas);
        }
        else
        {
            printf("%d CHUTE\n", pas);
        }
    }

    printf("SAUTS %d REFUS %d\n", sauts, refus);
    return 0;
}
