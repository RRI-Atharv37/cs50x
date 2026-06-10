#include <cs50.h>
#include <stdio.h>

int calc_quarters(int change);
int calc_dimes(int change);
int calc_fives(int change);
int calc_ones(int change);

int main(void)
{
    int change;
    int coins = 0;

    do
    {
        change = get_int("How much change do you need? ");
    } while (change < 0);

    int quarters = calc_quarters(change);
    change = change - (quarters * 25);

    int dimes = calc_dimes(change);
    change = change - (dimes * 10);

    int fives = calc_fives(change);
    change = change - (fives * 5);

    int ones = calc_ones(change);
    change = change - (ones * 1);

    printf("Change owed: %i\n", quarters + dimes + fives + ones);
}

int calc_quarters(int change)
{
    int quarters = 0;
    while (change >= 25)
    {
        quarters++;
        change = change - 25;
    }
    return quarters;
}

int calc_dimes(int change)
{
    int dimes = 0;
    while (change >= 10 && change < 25)
    {
        dimes++;
        change = change - 10;
    }
    return dimes;
}

int calc_fives(int change)
{
    int tens = 0;
    while (change >= 5 && change < 10)
    {
        tens++;
        change = change - 5;
    }
    return tens;
}

int calc_ones(int change)
{
    int ones = 0;
    while (change >= 1)
    {
        ones++;
        change = change - 1;
    }
    return ones;
}
