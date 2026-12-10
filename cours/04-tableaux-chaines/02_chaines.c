/*
 * LEÇON 4.2 — Les chaînes de caractères
 *
 * En C, une chaîne est un tableau de char terminé par le caractère nul '\0'.
 * "Salut" occupe 6 cases : 'S' 'a' 'l' 'u' 't' '\0'
 */
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    char prenom[] = "Alice"; /* tableau de 6 char, modifiable */
    const char *message = "Bonjour"; /* littéral : NE JAMAIS le modifier -> const */

    printf("%s %s\n", message, prenom);
    printf("Longueur de \"%s\" : %zu (sans compter le '\\0')\n", prenom, strlen(prenom));
    printf("Taille du tableau : %zu octets\n", sizeof prenom);

    /* Parcourir une chaîne caractère par caractère */
    for (size_t i = 0; prenom[i] != '\0'; i++) {
        prenom[i] = (char)toupper((unsigned char)prenom[i]);
    }
    printf("En majuscules : %s\n", prenom);

    /* --- Comparer : JAMAIS avec == (ça compare les adresses !) --- */
    if (strcmp("abc", "abc") == 0) {
        printf("strcmp : les chaines sont identiques\n");
    }

    /* --- Copier / concaténer en SÉCURITÉ --- */
    char nom_complet[32];
    /* snprintf respecte toujours la taille et termine par '\0' : c'est la façon
       la plus simple et sûre de construire une chaîne. */
    snprintf(nom_complet, sizeof nom_complet, "%s %s", "Marie", "Curie");
    printf("Nom complet : %s\n", nom_complet);

    /* strcpy / strcat ne vérifient pas la taille -> débordement possible.
       strncpy ne met pas toujours le '\0' final -> piège.
       Préférez snprintf (ou memcpy en connaissant les longueurs). */

    /* --- Chercher --- */
    const char *phrase = "Le langage C est rapide";
    const char *trouve = strstr(phrase, "C est");
    if (trouve != NULL) {
        printf("\"C est\" trouve a la position %td\n", trouve - phrase);
    }
    const char *premier_espace = strchr(phrase, ' ');
    if (premier_espace != NULL) {
        printf("Apres le premier espace : %s\n", premier_espace + 1);
    }

    /* --- Convertir nombre <-> texte --- */
    char texte[16];
    snprintf(texte, sizeof texte, "%d", 2026);
    printf("Le nombre 2026 en texte : \"%s\"\n", texte);

    /* --- Compter les voyelles --- */
    int voyelles = 0;
    for (const char *p = phrase; *p != '\0'; p++) {
        if (strchr("aeiouyAEIOUY", *p) != NULL) {
            voyelles++;
        }
    }
    printf("Voyelles dans la phrase : %d\n", voyelles);
    return 0;
}

/*
 * Les fonctions de <ctype.h> (toupper, isdigit, isalpha...) attendent un
 * unsigned char converti en int : écrivez toujours toupper((unsigned char)c).
 * Les accents (é, à...) en UTF-8 occupent PLUSIEURS octets : strlen("é") vaut 2 !
 */
