#include <cstdio>
#include <cstring>
#include <cmath>

// Jeu : une balle rebondit dans un carre autour d'un obstacle rond,
// le joueur pousse la balle a gauche (-1), a droite (1) ou rien (0)
const int PAS = 6000;

struct Etat {
    float x = 10.0f, y = 12.0f;
    float vx = 0.83f, vy = 0.61f;
};

void avancer(Etat& e, int entree) {
    e.vx += entree * 0.001f;
    float v = sqrtf(e.vx * e.vx + e.vy * e.vy);
    e.vx /= v;
    e.vy /= v;
    e.x += e.vx;
    e.y += e.vy;
    if (e.x < 0.0f) { e.x = -e.x; e.vx = -e.vx; }
    if (e.x > 40.0f) { e.x = 80.0f - e.x; e.vx = -e.vx; }
    if (e.y < 0.0f) { e.y = -e.y; e.vy = -e.vy; }
    if (e.y > 40.0f) { e.y = 80.0f - e.y; e.vy = -e.vy; }
    float dx = e.x - 20.0f, dy = e.y - 20.0f;
    float d = sqrtf(dx * dx + dy * dy);
    if (d < 8.0f && d > 0.0f) {
        float nx = dx / d, ny = dy / d;
        float p = e.vx * nx + e.vy * ny;
        if (p < 0.0f) {
            e.vx -= 2.0f * p * nx;
            e.vy -= 2.0f * p * ny;
        }
        e.x = 20.0f + nx * 8.0f;
        e.y = 20.0f + ny * 8.0f;
    }
}

// Valeur entiere de l'etat : les bits exacts de x
long long valeur(const Etat& e) {
    int bits = 0;
    memcpy(&bits, &e.x, sizeof(bits));
    return bits;
}

void dessiner(const Etat& e, int pas) {
    printf("Rejeu - pas %d\n", pas);
    for (int l = 0; l <= 20; l++) {
        for (int c = 0; c <= 40; c++) {
            float dx = c - 20.0f, dy = l * 2 - 20.0f;
            char car = '.';
            if (dx * dx + dy * dy <= 64.0f) car = '#';
            if (c == (int)(e.x + 0.5f) && l == (int)(e.y / 2 + 0.5f)) car = 'O';
            printf("%c", car);
        }
        printf("\n");
    }
}

int main() {
    static int entrees[PAS];
    static float originalX[PAS], originalY[PAS];

    // 1. La partie : on enregistre les entrees, pas les etats
    Etat partie;
    for (int i = 0; i < PAS; i++) {
        entrees[i] = (i / 7) % 3 - 1;
        avancer(partie, entrees[i]);
        originalX[i] = partie.x;
        originalY[i] = partie.y;
    }

    // 2. Le rejeu fidele, compare a chaque pas
    FILE* journal = fopen("journal.txt", "w");
    if (journal == nullptr) return 1;
    Etat rejeu;
    int differences = 0;
    for (int i = 0; i < PAS; i++) {
        avancer(rejeu, entrees[i]);
        Etat o;
        o.x = originalX[i];
        long long a = valeur(o), b = valeur(rejeu);
        if (a != b || originalY[i] != rejeu.y) differences++;
        if (i < 40)
            fprintf(journal, "pas : %d, original : %lld, rejeu : %lld, ecart : %lld\n",
                    i + 1, a, b, a > b ? a - b : b - a);
        if (i == 29) dessiner(rejeu, i + 1);
    }
    fclose(journal);
    printf("pas differents dans le rejeu fidele : %d\n", differences);

    // 3. Divergence : x modifie de son dernier chiffre au pas 40
    Etat faux;
    int premier = 0, visible = 0;
    long long ecartPremier = 0;
    for (int i = 0; i < PAS; i++) {
        avancer(faux, entrees[i]);
        if (i == 39) faux.x = nextafterf(faux.x, 100.0f);
        Etat o;
        o.x = originalX[i];
        long long a = valeur(o), b = valeur(faux);
        if (premier == 0 && (a != b || originalY[i] != faux.y)) {
            premier = i + 1;
            ecartPremier = a > b ? a - b : b - a;
        }
        // Visible a l'oeil : au moins une unite (une case a l'ecran)
        if (visible == 0 && (fabsf(originalX[i] - faux.x) >= 1.0f || fabsf(originalY[i] - faux.y) >= 1.0f))
            visible = i + 1;
    }
    FILE* f = fopen("divergence.txt", "w");
    if (f == nullptr) return 1;
    fprintf(f, "premier pas divergent : %d, pas ou ca se voit : %d, ecart au premier : %lld\n",
            premier, visible, ecartPremier);
    fclose(f);
    return 0;
}
