#include <stdio.h>
#include <cs50.h>

void rows(int left_bricks, int spaces, int right_bricks);

int main(void)
{
    int height;
    int spaces;

    do
    {
        height = get_int("What's the height of the pyramid? ");
    } while (height < 1 || height > 8);

    for (int i = 0; i < height; i++)
    {
        spaces = height - (i + 1);
        rows(i + 1, spaces, i + 1);
    }
}

void rows(int left_bricks, int spaces, int right_bricks)
{
    for (int i = 0; i < spaces; i++)
    {
        printf(" ");
    }

    for (int j = 0; j < left_bricks; j++)
    {
        printf("#");
    }

    printf("  ");

    for (int k = 0; k < right_bricks; k++)
    {
        printf("#");
    }

    printf("\n");
}
