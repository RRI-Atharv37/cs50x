#include <stdio.h>
#include <cs50.h>

void rows(int bricks, int spaces);

int main(void)
{
    int height;
    int spaces;

    do
    {
        height = get_int("What's the height of the pyramid? ");
    } while (height < 1);

    for (int i = 0; i < height; i++)
    {
        spaces = height - (i + 1);
        rows(i + 1, spaces);
    }
}

void rows(int bricks, int spaces)
{
    for (int i = 0; i < spaces; i++)
    {
        printf(" ");
    }

    for (int j = 0; j < bricks; j++)
    {
        printf("#");
    }
    printf("\n");
}
