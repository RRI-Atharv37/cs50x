#include <ctype.h>
#include <cs50.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, string argv[])
{
    if (argc > 2 || argc < 2)
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    for (int i = 0, n = strlen(argv[1]); i < n; i++)
    {
        if (argv[1][i] < '0' || argv[1][i] > '9')
        {
            printf("Usage: ./caesar key\n");
            return 1;
        }
    }

    int key = atoi(argv[1]);
    string pt = get_string("plaintext:  ");
    printf("ciphertext: ");

    for (int i = 0, n = strlen(pt); i < n; i++)
    {
        if (isupper(pt[i]))
        {
            char c = ((pt[i] - 'A') + key) % 26 + 'A';
            printf("%c", c);
        }
        else if (islower(pt[i]))
        {
            char c = ((pt[i] - 'a') + key) % 26 + 'a';
            printf("%c", c);
        }
        else
        {
            printf("%c", pt[i]);
        }
    }
    printf("\n");
}
