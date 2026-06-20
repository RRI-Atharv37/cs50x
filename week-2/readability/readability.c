#include <ctype.h>
#include <cs50.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

// total letters - L
// total sentences - S
// total words

int cletters(string sentence);
int csentences(string sentence);
int cwords(string sentence);

int main(void)
{
    string sentence = get_string("Text: ");

    int letters = cletters(sentence);
    int sentences = csentences(sentence);
    int words = cwords(sentence);

    // printf("Letters: %i\n", letters);
    // printf("Words: %i\n", words);
    // printf("Sentences: %i\n", sentences);

    float avg_letters = ((float)letters / words) * 100;     // avg number of letters per 100 words
    float avg_sentences = ((float)sentences / words) * 100; // avg number of sentences per 100 words
    float index = (0.0588 * avg_letters) - (0.296 * avg_sentences) - 15.8;
    // printf("float index:%f\n", index);

    int rounded = round(index);

    if (rounded < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (rounded > 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", rounded);
    }
}

int cletters(string sentence)
{
    int clet = 0;

    for (int i = 0, n = strlen(sentence); i < n; i++)
    {
        int upper = toupper(sentence[i]);
        if (upper >= 'A' && upper <= 'Z')
        {
            // clet += sentence[upper - 'A'];
            clet++;
        }
    }

    return clet;
}

int csentences(string sentence)
{
    int csent = 0;

    for (int i = 0, n = strlen(sentence); i < n; i++)
    {
        if (sentence[i] == '.' || sentence[i] == '!' || sentence[i] == '?')
        {
            csent++;
        }
    }
    return csent;
}

int cwords(string sentence)
{
    int cwords = 1;

    for (int i = 0, n = strlen(sentence); i < n; i++)
    {
        if (sentence[i] == ' ')
        {
            cwords++;
        }
    }
    return cwords;
}
