#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <ctime>

const int MAXN = 1600;
const double RAYON = 5.0;
const int MAXP = MAXN * (MAXN - 1) / 2;

double px[MAXN], py[MAXN];
int paireNaif[MAXP], paireGrille[MAXP];
int tete[1000000], suivant[MAXN];

// Generateur a graine fixe : memes disques a chaque lancement
unsigned int graine = 12345;
double hasard(double max) {
    graine = graine * 1103515245u + 12345u;
    return ((graine >> 16) % 32768) / 32768.0 * max;
}

bool touche(int i, int j) {
    double dx = px[i] - px[j], dy = py[i] - py[j];
    return dx * dx + dy * dy <= 4.0 * RAYON * RAYON;
}

long long naif(int n, int& trouvees) {
    long long tests = 0;
    trouvees = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            tests++;
            if (touche(i, j)) paireNaif[trouvees++] = i * n + j;
        }
    return tests;
}

long long grille(int n, double monde, double cote, int& trouvees) {
    int cases = (int)(monde / cote) + 1;
    for (int c = 0; c < cases * cases; c++) tete[c] = -1;
    for (int i = 0; i < n; i++) {
        int c = (int)(py[i] / cote) * cases + (int)(px[i] / cote);
        suivant[i] = tete[c];
        tete[c] = i;
    }
    long long tests = 0;
    trouvees = 0;
    for (int i = 0; i < n; i++) {
        int col = (int)(px[i] / cote), lig = (int)(py[i] / cote);
        // La case du disque et les huit cases voisines
        for (int dl = -1; dl <= 1; dl++)
            for (int dc = -1; dc <= 1; dc++) {
                int c = col + dc, l = lig + dl;
                if (c < 0 || l < 0 || c >= cases || l >= cases) continue;
                for (int j = tete[l * cases + c]; j >= 0; j = suivant[j]) {
                    if (j <= i) continue;
                    tests++;
                    if (touche(i, j)) paireGrille[trouvees++] = i * n + j;
                }
            }
    }
    return tests;
}

int comparer(const void* a, const void* b) {
    return *(const int*)a - *(const int*)b;
}

double microsecondes(clock_t debut, int repetitions) {
    return (clock() - debut) * 1000000.0 / CLOCKS_PER_SEC / repetitions;
}

int main() {
    const int tailles[5] = {100, 200, 400, 800, 1600};
    const double cotes[4] = {10.0, 20.0, 40.0, 80.0};
    FILE* f = fopen("mesures.txt", "w");
    if (f == nullptr) return 1;

    for (int t = 0; t < 5; t++) {
        int n = tailles[t];
        // Densite constante : la surface grandit avec le nombre de disques
        double monde = sqrt(n * 2500.0);
        for (int i = 0; i < n; i++) {
            px[i] = hasard(monde);
            py[i] = hasard(monde);
        }

        const int R = 2000;
        int nn = 0, ng = 0;
        long long testsNaif = 0, testsGrille = 0;
        clock_t d = clock();
        for (int r = 0; r < R; r++) testsNaif = naif(n, nn);
        double usNaif = microsecondes(d, R);
        d = clock();
        for (int r = 0; r < R; r++) testsGrille = grille(n, monde, 20.0, ng);
        double usGrille = microsecondes(d, R);

        qsort(paireNaif, nn, sizeof(int), comparer);
        qsort(paireGrille, ng, sizeof(int), comparer);
        bool pareil = nn == ng;
        for (int i = 0; pareil && i < nn; i++) pareil = paireNaif[i] == paireGrille[i];
        printf("n=%d collisions naif=%d grille=%d identiques=%s\n", n, nn, ng, pareil ? "oui" : "NON");

        // Essai de plusieurs tailles de case
        for (int k = 0; k < 4; k++) {
            clock_t e = clock();
            long long tests = 0;
            for (int r = 0; r < R; r++) tests = grille(n, monde, cotes[k], ng);
            printf("  cote=%.0f tests=%lld us=%.1f collisions=%d\n",
                   cotes[k], tests, microsecondes(e, R), ng);
        }

        fprintf(f, "disques : %d, naif tests : %lld, grille tests : %lld, naif us : %.0f, grille us : %.0f\n",
                n, testsNaif, testsGrille, usNaif, usGrille);
    }
    fclose(f);
    return 0;
}
