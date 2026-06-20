#include <ctype.h>
#include <cs50.h>
#include <stdio.h>
#include <string.h>

int scores[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

int calc(string letter);

int main(void)
{
    string p1 = get_string("Player 1: ");
    string p2 = get_string("Player 2: ");

    int s1 = calc(p1);
    int s2 = calc(p2);

    if (s1 > s2)
    {
        printf("Player 1 wins!\n");
    }
    else if (s1 < s2)
    {
        printf("Player 2 wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }
}

int calc(string letter)
{
    int score = 0;

    for (int i = 0, n = strlen(letter); i < n; i++)
    {
        int upper = toupper(letter[i]);
        if (upper >= 'A' && upper <= 'Z')
        {
            score += scores[upper - 'A'];
        }
    }

    return score;
}
