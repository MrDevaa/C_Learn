/* Exercice 4 — Inverser une chaîne "sur place" et tester si un mot est un palindrome. */
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

static void inverser(char *s)
{
    size_t n = strlen(s);
    if (n < 2) {
        return;
    }
    for (size_t i = 0, j = n - 1; i < j; i++, j--) {
        char tmp = s[i];
        s[i] = s[j];
        s[j] = tmp;
    }
}

static bool est_palindrome(const char *s)
{
    size_t n = strlen(s);
    if (n == 0) {
        return true;
    }
    for (size_t i = 0, j = n - 1; i < j; i++, j--) {
        if (tolower((unsigned char)s[i]) != tolower((unsigned char)s[j])) {
            return false;
        }
    }
    return true;
}

int main(void)
{
    char mot[] = "Bonjour";
    inverser(mot);
    printf("Bonjour a l'envers : %s\n", mot);

    const char *tests[] = {"Kayak", "radar", "langage", "Ressasser", "C"};
    for (size_t i = 0; i < sizeof tests / sizeof tests[0]; i++) {
        printf("%-10s %s un palindrome\n", tests[i], est_palindrome(tests[i]) ? "est" : "n'est pas");
    }
    return 0;
}
