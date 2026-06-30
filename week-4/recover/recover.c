#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

typedef uint8_t BYTE;
#define BLOCK_SIZE 512

bool is_jpeg(const BYTE *buffer);
FILE *open_image(int file_count);
void write_block(const BYTE *buffer, FILE *img);

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("usage ./recover image\n");
        return 1;
    }

    FILE *card = fopen(argv[1], "r");
    if (card == NULL)
    {
        printf("couldn't open file %s\n", argv[1]);
        return 1;
    }

    FILE *img = NULL;
    int file_count = 0;

    BYTE buffer[BLOCK_SIZE];
    while (fread(buffer, sizeof(BYTE), BLOCK_SIZE, card) == BLOCK_SIZE)
    {
        if (is_jpeg(buffer))
        {
            if (img != NULL)
            {
                fclose(img);
            }

            img = open_image(file_count);
            if (img == NULL)
            {
                fclose(card);
                printf("couldn't create output image\n");
                return 1;
            }
            file_count++;
        }

        if (!img)
            continue;
        write_block(buffer, img);
    }

    if (img != NULL)
        fclose(img);
    fclose(card);
    return 0;
}

bool is_jpeg(const BYTE *buffer)
{
    return (buffer[0] == 0xff &&
            buffer[1] == 0xd8 &&
            buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0);
}

FILE *open_image(int file_count)
{
    char filename[8];
    sprintf(filename, "%03i.jpg", file_count);
    return fopen(filename, "w");
}

void write_block(const BYTE *buffer, FILE *img)
{
    fwrite(buffer, sizeof(BYTE), BLOCK_SIZE, img);
}
