#include <stdio.h>
#include <ctype.h>
int main()
{
    FILE *fp;
    int ch, characters = 0, words = 0, lines = 0;
    int digits = 0, alphabets = 0, spaces = 0;
    int special = 0, inWord = 0, last = '\n';
    fp = fopen("notes.txt", "r");
    if (fp == NULL)
    {
        printf("File not found!");
        return 1;
    }
    while ((ch = fgetc(fp)) != EOF)
    {
        characters++;
        if (isalpha((unsigned char)ch))
            alphabets++;
        else if (isdigit((unsigned char)ch))
            digits++;
        else if (ch == ' ')
            spaces++;
        else if (!isspace((unsigned char)ch))
            special++;
        if (ch == '\n')
            lines++;
        if (isspace((unsigned char)ch))
            inWord = 0;
        else if (!inWord)
        {
            words++;
            inWord = 1;
        }
        last = ch;
    }
    if (characters > 0 && last != '\n')
        lines++;
    if (ferror(fp))
    {
        printf("Error reading file!");
        fclose(fp);
        return 1;
    }
    printf("Characters = %d\n", characters);
    printf("Words = %d\n", words);
    printf("Lines = %d\n", lines);
    printf("Digits = %d\n", digits);
    printf("Alphabets = %d\n", alphabets);
    printf("Spaces = %d\n", spaces);
    printf("Special Characters = %d\n", special);
    fclose(fp);
    return 0;
}