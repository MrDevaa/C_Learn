/* Exercice 2 — FizzBuzz : de 1 à 30, "Fizz" si multiple de 3, "Buzz" si multiple
   de 5, "FizzBuzz" si multiple des deux, sinon le nombre. */
#include <stdio.h>

int main(void)
{
    for (int i = 1; i <= 30; i++) {
        if (i % 15 == 0) { /* tester le cas le plus spécifique en premier */
            printf("FizzBuzz\n");
        } else if (i % 3 == 0) {
            printf("Fizz\n");
        } else if (i % 5 == 0) {
            printf("Buzz\n");
        } else {
            printf("%d\n", i);
        }
    }
    return 0;
}
