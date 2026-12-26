#include <cstdio>
#include <cstdlib>

struct Case {
    long long colonne, ligne;
};

int comparer(const void* a, const void* b) {
    const Case* x = (const Case*)a;
    const Case* y = (const Case*)b;
    if (x->colonne != y->colonne) return x->colonne < y->colonne ? -1 : 1;
    if (x->ligne != y->ligne) return x->ligne < y->ligne ? -1 : 1;
    return 0;
}

int main() {
    long long largeur = 0, hauteur = 0, cote = 0, n = 0;
    if (scanf("%lld %lld %lld %lld", &largeur, &hauteur, &cote, &n) != 4) return 0;

    Case* cases = new Case[n > 0 ? n : 1];
    for (long long i = 0; i < n; i++) {
        long long x = 0, y = 0;
        if (scanf("%lld %lld", &x, &y) != 2) return 0;
        cases[i].colonne = cote == 0 ? 0 : x / cote;
        cases[i].ligne = cote == 0 ? 0 : y / cote;
    }
    qsort(cases, n, sizeof(Case), comparer);

    long long grille = 0, debut = 0;
    while (debut < n) {
        long long fin = debut;
        while (fin < n && comparer(&cases[debut], &cases[fin]) == 0) fin++;
        long long k = fin - debut;
        long long tests = k * (k - 1) / 2;
        printf("case %lld %lld %lld %lld\n", cases[debut].colonne, cases[debut].ligne, k, tests);
        grille += tests;
        debut = fin;
    }

    long long naif = n * (n - 1) / 2;
    printf("NAIF %lld\n", naif);
    printf("GRILLE %lld\n", grille);
    printf("EPARGNES %lld\n", naif - grille);
    delete[] cases;
    return 0;
}
