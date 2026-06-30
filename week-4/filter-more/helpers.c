#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int average = round((image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed) / 3.0);
            image[i][j].rgbtBlue = average;
            image[i][j].rgbtGreen = average;
            image[i][j].rgbtRed = average;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            RGBTRIPLE temp = image[i][j];
            image[i][j] = image[i][width - j - 1];
            image[i][width - j - 1] = temp;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int totalBlue = 0;
            int totalGreen = 0;
            int totalRed = 0;
            float count = 0.0;

            for (int r = -1; r <= 1; r++)
            {
                for (int c = -1; c <= 1; c++)
                {
                    int nr = i + r;
                    int nc = j + c;

                    if (nr >= 0 && nr < height && nc >= 0 && nc < width)
                    {
                        totalBlue += copy[nr][nc].rgbtBlue;
                        totalGreen += copy[nr][nc].rgbtGreen;
                        totalRed += copy[nr][nc].rgbtRed;
                        count++;
                    }
                }
            }

            image[i][j].rgbtBlue = round(totalBlue / count);
            image[i][j].rgbtGreen = round(totalGreen / count);
            image[i][j].rgbtRed = round(totalRed / count);
        }
    }

    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    int gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float gxb = 0, gxg = 0, gxr = 0;
            float gyb = 0, gyg = 0, gyr = 0;

            for (int r = -1; r <= 1; r++)
            {
                for (int c = -1; c <= 1; c++)
                {
                    int nr = i + r;
                    int nc = j + c;

                    if (nr >= 0 && nr < height && nc >= 0 && nc < width)
                    {
                        int wx = gx[r + 1][c + 1];
                        int wy = gy[r + 1][c + 1];

                        gxb += copy[nr][nc].rgbtBlue * wx;
                        gxg += copy[nr][nc].rgbtGreen * wx;
                        gxr += copy[nr][nc].rgbtRed * wx;

                        gyb += copy[nr][nc].rgbtBlue * wy;
                        gyg += copy[nr][nc].rgbtGreen * wy;
                        gyr += copy[nr][nc].rgbtRed * wy;
                    }
                }
            }

            int fb = round(sqrt(gxb * gxb + gyb * gyb));
            int fg = round(sqrt(gxg * gxg + gyg * gyg));
            int fr = round(sqrt(gxr * gxr + gyr * gyr));

            if (fb > 255)
                fb = 255;
            if (fg > 255)
                fg = 255;
            if (fr > 255)
                fr = 255;

            image[i][j].rgbtBlue = fb;
            image[i][j].rgbtGreen = fg;
            image[i][j].rgbtRed = fr;
        }
    }

    return;
}
