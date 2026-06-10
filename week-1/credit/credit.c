#include <cs50.h>
#include <stdio.h>

int cc_length(long long n);
int first_num(long long n);
int first_two_num(long long n);

int main(void)
{
    long long cc;
    long long original_cc;
    long long n = 0;
    do
    {
        cc = get_long_long("What's your credit card number? ");
        original_cc = cc;
    } while (cc < 0);

    // luhn's
    int sum = 0;
    int position = 0;

    while (cc > 0)
    {
        int digit = cc % 10;
        cc /= 10;
        position++;

        // printf("pos: %i\n", digit);

        if (position % 2 == 0)
        {
            // printf("%i doubled\n", digit);
            digit *= 2;

            if (digit > 9)
            {
                digit = (digit / 10) + (digit % 10);
                sum += digit;
            }
            else
            {
                sum += digit;
            }
        }
        else
        {
            // printf("%i gets kept\n", digit);
            sum += digit;
        }
    }
    // printf("sum: %i\n", sum);

    if ((sum % 10) != 0)
    {
        printf("INVALID\n");
    }
    else
    {
        // starting numbers || length
        // American Express: 34 or 37 || 15
        // MasterCard: 51-55 || 16
        // Visa: 4 || 13 and 16

        int length = cc_length(original_cc);
        int ffn = first_num(original_cc);     // first number
        int ftn = first_two_num(original_cc); // first two numbers

        // printf("length: %i\n", length);
        // printf("first number: %i\n", ffn);
        // printf("first two: %i\n", ftn);

        if (length == 15 && (ftn == 34 || ftn == 37))
        {
            printf("AMEX\n");
        }
        else if (length == 16 && (ftn >= 51 && ftn <= 55))
        {
            printf("MASTERCARD\n");
        }
        else if ((length == 13 || length == 16) && ffn == 4)
        {
            printf("VISA\n");
        }
        else
        {
            printf("INVALID\n");
        }
    }
}

int cc_length(long long n)
{
    int length = 0;
    while (n)
    {
        n /= 10;
        length++;
    }
    return length;
}

int first_num(long long n)
{
    while (n >= 10)
    {
        n /= 10;
    }
    return n;
}

int first_two_num(long long n)
{
    while (n >= 100)
    {
        n /= 10;
    }
    return n;
}
