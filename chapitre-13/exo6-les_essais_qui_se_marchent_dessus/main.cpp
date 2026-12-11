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
    long long pause = 0;
    int n = 0;
    long long dernierValable = 0;
    bool aUnValable = false;
    int valables = 0;
    int okValables = 0;

    if (scanf("%lld", &pause) != 1) return 0;
    if (scanf("%d", &n) != 1) n = 0;

    for (int i = 1; i <= n; i++)
    {
        long long instant = 0;
        char resultat[16];
        if (scanf("%lld %15s", &instant, resultat) != 2) break;

        bool valable = false;
        if (!aUnValable) valable = true;
        else if (instant - dernierValable >= pause) valable = true;

        if (valable)
        {
            printf("%d %lld VALABLE\n", i, instant);
            valables++;
            if (memes(resultat, "OK")) okValables++;
            dernierValable = instant;
            aUnValable = true;
        }
        else
        {
            printf("%d %lld TROP TOT\n", i, instant);
        }
    }

    printf("VALABLES %d\n", valables);
    printf("OK VALABLES %d\n", okValables);
    if (okValables == valables) printf("VERDICT STABLE\n");
    else printf("VERDICT INSTABLE\n");
    return 0;
}
