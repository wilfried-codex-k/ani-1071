#include <cstdio>

bool memes(const char* a, const char* b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

int main()
{
    int n = 0;
    int images = 0;
    int perdus = 0;
    int enAttente = 0;
    bool ouverte = false;

    if (scanf("%d", &n) != 1) n = 0;

    for (int i = 0; i < n; i++)
    {
        char operation[64];
        if (scanf("%63s", operation) != 1) break;

        if (memes(operation, "CLEAR"))
        {
            if (ouverte)
            {
                perdus = perdus + enAttente;
                enAttente = 0;
                printf("rouverte\n");
            }
            else
            {
                printf("ouverte\n");
            }
            ouverte = true;
        }
        else if (memes(operation, "DESSIN"))
        {
            if (ouverte)
            {
                enAttente++;
                printf("dessine\n");
            }
            else
            {
                perdus++;
                printf("perdu\n");
            }
        }
        else if (memes(operation, "DISPLAY"))
        {
            if (ouverte)
            {
                images++;
                enAttente = 0;
                ouverte = false;
                printf("presentee\n");
            }
            else
            {
                printf("ignoree\n");
            }
        }
    }

    if (ouverte) perdus = perdus + enAttente;

    printf("IMAGES %d\n", images);
    printf("PERDUS %d\n", perdus);
    return 0;
}
