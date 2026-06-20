#include <ctype.h>
#include <cs50.h>
#include <stdio.h>
#include <string.h>

int main(int argc, string argv[])
{
    // printf("argc = %i\n", argc);

    if (argc > 2 || argc < 2)
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    if (strlen(argv[1]) != 26)
    {
        printf("Key must contain 26 characters.\n");
        return 1;
    }

    for (int i = 0, n = strlen(argv[1]); i < n; i++)
    {
        if ((argv[1][i] < 'A' || argv[1][i] > 'Z') && (argv[1][i] < 'a' || argv[1][i] > 'z'))
        {
            printf("Usage: ./substitution key\n");
            return 1;
        }

        for (int j = i + 1; j < n; j++)
        {
            if (tolower(argv[1][i]) == tolower(argv[1][j]))
            {
                printf("Key must not contain duplicate characters!\n");
                return 1;
            }
        }
    }

    string key = argv[1];
    string pt = get_string("plaintext:  ");
    printf("ciphertext: ");

    for (int i = 0, n = strlen(pt); i < n; i++)
    {
        if (pt[i] >= 'A' && pt[i] <= 'Z')
        {
            int sub = pt[i] - 'A';
            printf("%c", toupper(key[sub]));
        }
        else if (pt[i] >= 'a' && pt[i] <= 'z')
        {
            int sub = pt[i] - 'a';
            printf("%c", tolower(key[sub]));
        }
        else
        {
            printf("%c", pt[i]);
        }
    }

    printf("\n");
}
