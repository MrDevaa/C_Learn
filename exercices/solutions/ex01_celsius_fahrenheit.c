/* Exercice 1 — Table de conversion Celsius -> Fahrenheit de -20 à 40 °C, pas de 10. */
#include <stdio.h>

int main(void)
{
    printf("Celsius | Fahrenheit\n");
    printf("--------+-----------\n");
    for (int c = -20; c <= 40; c += 10) {
        double f = c * 9.0 / 5.0 + 32.0; /* 9.0 et non 9 : sinon division entière */
        printf("%7d | %9.1f\n", c, f);
    }
    return 0;
}
