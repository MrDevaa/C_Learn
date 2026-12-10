/*
 * LEÇON 10.2 — Les opérations bit à bit
 *
 * Utile pour : options/drapeaux, matériel (Arduino, microcontrôleurs),
 * compression, réseau, optimisation.
 */
#include <stdint.h>
#include <stdio.h>

/* Afficher les 8 bits d'un octet */
static void afficher_bits(uint8_t octet)
{
    for (int i = 7; i >= 0; i--) {
        putchar((octet >> i) & 1u ? '1' : '0');
    }
}

/* Des "drapeaux" : chacun occupe un bit différent */
enum {
    DROIT_LECTURE = 1u << 0,   /* 0000 0001 */
    DROIT_ECRITURE = 1u << 1,  /* 0000 0010 */
    DROIT_EXECUTION = 1u << 2, /* 0000 0100 */
};

int main(void)
{
    uint8_t a = 0x5A; /* 0101 1010 */
    uint8_t b = 0x0F; /* 0000 1111 */

    printf("a      = "); afficher_bits(a); printf("\n");
    printf("b      = "); afficher_bits(b); printf("\n");
    printf("a & b  = "); afficher_bits((uint8_t)(a & b)); printf("  (ET)\n");
    printf("a | b  = "); afficher_bits((uint8_t)(a | b)); printf("  (OU)\n");
    printf("a ^ b  = "); afficher_bits((uint8_t)(a ^ b)); printf("  (OU exclusif)\n");
    printf("~a     = "); afficher_bits((uint8_t)~a); printf("  (NON)\n");
    printf("a << 1 = "); afficher_bits((uint8_t)(a << 1)); printf("  (decalage gauche = x2)\n");
    printf("a >> 2 = "); afficher_bits((uint8_t)(a >> 2)); printf("  (decalage droite = /4)\n");

    /* Utilisation des drapeaux */
    unsigned int droits = 0;
    droits |= DROIT_LECTURE;            /* activer un bit */
    droits |= DROIT_ECRITURE;
    droits &= ~(unsigned)DROIT_ECRITURE; /* désactiver un bit */
    droits ^= DROIT_EXECUTION;          /* inverser un bit */

    printf("\nLecture   : %s\n", (droits & DROIT_LECTURE) ? "oui" : "non");
    printf("Ecriture  : %s\n", (droits & DROIT_ECRITURE) ? "oui" : "non");
    printf("Execution : %s\n", (droits & DROIT_EXECUTION) ? "oui" : "non");

    /* Astuce : un nombre est pair si son bit de poids faible vaut 0 */
    for (unsigned n = 0; n < 6; n++) {
        printf("%u est %s\n", n, (n & 1u) ? "impair" : "pair");
    }

    /* Bonne pratique : faire les opérations bit à bit sur des types NON SIGNÉS
       (unsigned, uint8_t, uint32_t...). Sur des signés, certains décalages
       sont des comportements indéfinis. */
    return 0;
}
