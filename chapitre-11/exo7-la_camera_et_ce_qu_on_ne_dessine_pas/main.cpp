#include <cstdio>

int main()
{
    long long vx = 0;
    long long vy = 0;
    long long vl = 0;
    long long vh = 0;
    long long cx = 0;
    long long cy = 0;
    long long sl = 0;
    long long sh = 0;
    int n = 0;
    int visibles = 0;
    int ecartes = 0;

    if (scanf("%lld %lld %lld %lld", &vx, &vy, &vl, &vh) != 4) return 0;
    if (scanf("%lld %lld %lld %lld", &cx, &cy, &sl, &sh) != 4) return 0;
    if (scanf("%d", &n) != 1) n = 0;

    long long gauche = cx - sl / 2;
    long long droite = cx + sl / 2;
    long long haut = cy - sh / 2;
    long long bas = cy + sh / 2;

    for (int i = 0; i < n; i++)
    {
        long long x = 0;
        long long y = 0;
        if (scanf("%lld %lld", &x, &y) != 2) break;

        bool vueValide = (sl > 0 && sh > 0);
        bool dedans = vueValide && x >= gauche && x <= droite && y >= haut && y <= bas;

        if (dedans)
        {
            long long ecranX = vx + (x - gauche) * vl / sl;
            long long ecranY = vy + (y - haut) * vh / sh;
            printf("%lld %lld\n", ecranX, ecranY);
            visibles++;
        }
        else
        {
            printf("HORS VUE\n");
            ecartes++;
        }
    }

    printf("VISIBLES %d\n", visibles);
    printf("ECARTES %d\n", ecartes);
    return 0;
}
