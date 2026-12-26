#include <cstdio>
#include <cstring>

int main() {
    long long insertions = 0, depart = 0;
    int n = 0;
    if (scanf("%lld %lld %d", &insertions, &depart, &n) != 3) return 0;

    long long mini = 0, maxi = 0;
    for (int r = 0; r < n; r++) {
        char regle[16];
        long long k = 0;
        if (scanf("%15s", regle) != 1) break;
        bool doubler = strcmp(regle, "DOUBLE") == 0;
        if (!doubler && scanf("%lld", &k) != 1) break;

        long long capacite = depart, taille = 0, agrandir = 0, copies = 0;
        for (long long i = 0; i < insertions; i++) {
            if (taille == capacite) {
                if (!doubler && k == 0) break;
                agrandir++;
                copies += taille;
                if (!doubler) capacite += k;
                else if (capacite == 0) capacite = 1;
                else capacite *= 2;
            }
            taille++;
        }

        if (doubler) printf("DOUBLE");
        else printf("PAS%lld", k);
        printf(" %lld %lld %lld\n", agrandir, copies, capacite);

        if (r == 0 || copies < mini) mini = copies;
        if (r == 0 || copies > maxi) maxi = copies;
    }

    printf("MOINS DE COPIES %lld\n", mini);
    printf("RAPPORT %lld\n", mini == 0 ? 0 : maxi * 100 / mini);
    return 0;
}
