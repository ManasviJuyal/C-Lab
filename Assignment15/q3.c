#include <stdio.h>
int main()
{
    FILE *src, *dest;
    int ch, count = 0;
    src = fopen("sources.txt", "r");
    if (src == NULL)
    {
        printf("Unable to open source file!");
        return 1;
    }
    dest = fopen("destination.txt", "w");
    if (dest == NULL){
        printf("Unable to create destination file!");
        fclose(src);
        return 1;
    }
    while ((ch = fgetc(src)) != EOF)
    {
        if (fputc(ch, dest) == EOF){
            printf("Error writing file!");
            fclose(src);
            fclose(dest);
            return 1;
        }
        count++;
    }
    if (ferror(src))
        printf("Error reading source file!");
    else
        printf("Total characters copied = %d\n", count);
    fclose(src);
    fclose(dest);
    return 0;
}