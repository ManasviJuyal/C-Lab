#include <stdio.h>
#include <string.h>
int main()
{
    FILE *fp;
    char line[500], longest[500] = "";
    int lineNo = 0, maxLength = 0, len;
    fp = fopen("story.txt", "r");
    if (fp == NULL)
    {
        printf("File not found!");
        return 1;
    }
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        lineNo++;
        printf("%d. %s", lineNo, line);
        len = strlen(line);
        if (len > 0 && line[len - 1] == '\n')
            len--;
        if (len > maxLength) {
            maxLength = len;
            strcpy(longest, line);
         } }
    if (ferror(fp))
    {
        printf("Error reading file!");
        fclose(fp);
        return 1;
    }
    printf("\nTotal lines = %d", lineNo);
    printf("\nLongest line = %s", longest);
    printf("\nLength = %d characters\n", maxLength);
    fclose(fp);
    return 0;
}