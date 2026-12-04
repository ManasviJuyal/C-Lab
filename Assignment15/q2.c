#include <stdio.h>
#include <ctype.h>
int main()
{
    FILE *fp;
    int ch, characters = 0, words = 0, lines = 0;
    int inWord = 0, lastChar = '\n';
    fp = fopen("notes.txt", "r");
    if (fp == NULL){
        printf("File not found!");
        return 1;
    }
    while ((ch = fgetc(fp)) != EOF){
        putchar(ch);
        characters++;
        if (ch == '\n')
            lines++;
        if (isspace((unsigned char)ch)){
            inWord = 0;
        }
        else if (!inWord){
            words++;
            inWord = 1;
        }
        lastChar = ch;
    }
    if (characters > 0 && lastChar != '\n')
        lines++;
    printf("\n\nCharacters = %d", characters);
    printf("\nWords = %d", words);
    printf("\nLines = %d\n", lines);
    if (ferror(fp))
        printf("Error reading file!");
    fclose(fp);
    return 0;
}