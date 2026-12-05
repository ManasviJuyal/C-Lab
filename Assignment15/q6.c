#include <stdio.h>
#include <string.h>
int main()
{
    FILE *fp, *out;
    char word[100], replace[100];
    char line[1000], result[5000];
    char *pos, *start;
    int count = 0;
    fp = fopen("input.txt", "r");
    if (fp == NULL)
    {
        printf("Unable to open input file!");
        return 1;
    }
    out = fopen("output.txt", "w");
    if (out == NULL)
    {
        printf("Unable to create output file!");
        fclose(fp);
        return 1;
    }
    printf("Enter word to search: ");
    scanf("%99s", word);
    printf("Enter replacement word: ");
    scanf("%99s", replace);
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        result[0] = '\0';
        start = line;
        while ((pos = strstr(start, word)) != NULL)
        {
            strncat(result, start, pos - start);
            strcat(result, replace);
            start = pos + strlen(word);
            count++;
        }
        strcat(result, start);
        if (fputs(result, out) == EOF)
        {
            printf("Error writing output file!");
            fclose(fp);
            fclose(out);
            return 1;
        }
    }
    if (ferror(fp))
        printf("Error reading input file!");
    else
        printf("\nTotal replacements = %d\n", count);
    fclose(fp);
    fclose(out);
    printf("Modified content saved in output.txt");
    return 0;
}