/*
 * LEÇON 2.2 — switch : choisir parmi plusieurs valeurs ENTIÈRES (int, char, enum)
 */
#include <stdio.h>

int main(void)
{
    int jour = 3;

    switch (jour) {
    case 1:
        printf("Lundi\n");
        break; /* sans break, l'exécution "tombe" dans le case suivant ! */
    case 2:
        printf("Mardi\n");
        break;
    case 3:
        printf("Mercredi\n");
        break;
    case 6:
    case 7: /* plusieurs case pour le même code : volontaire ici */
        printf("Week-end !\n");
        break;
    default: /* bonne pratique : toujours prévoir un default */
        printf("Autre jour\n");
        break;
    }

    char operation = '*';
    int a = 6, b = 7;
    switch (operation) {
    case '+':
        printf("%d\n", a + b);
        break;
    case '*':
        printf("%d\n", a * b);
        break;
    default:
        printf("Operation inconnue\n");
        break;
    }
    return 0;
}
