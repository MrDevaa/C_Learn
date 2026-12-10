/* Exercice 5 — Min, max, moyenne et écart-type d'un tableau, en UNE fonction
   qui renvoie plusieurs résultats grâce à une structure. */
#include <math.h>
#include <stdio.h>

typedef struct {
    double min, max, moyenne, ecart_type;
} Stats;

static Stats calculer_stats(const double *t, size_t n)
{
    Stats s = {t[0], t[0], 0.0, 0.0};
    double somme = 0.0;
    for (size_t i = 0; i < n; i++) {
        somme += t[i];
        if (t[i] < s.min) {
            s.min = t[i];
        }
        if (t[i] > s.max) {
            s.max = t[i];
        }
    }
    s.moyenne = somme / (double)n;

    double variance = 0.0;
    for (size_t i = 0; i < n; i++) {
        variance += (t[i] - s.moyenne) * (t[i] - s.moyenne);
    }
    s.ecart_type = sqrt(variance / (double)n);
    return s;
}

int main(void)
{
    double notes[] = {12.5, 8.0, 15.0, 17.5, 10.0, 13.0};
    Stats s = calculer_stats(notes, sizeof notes / sizeof notes[0]);
    printf("min=%.1f max=%.1f moyenne=%.2f ecart-type=%.2f\n", s.min, s.max, s.moyenne,
           s.ecart_type);
    return 0;
}
