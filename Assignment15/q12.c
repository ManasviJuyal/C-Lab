#include <stdio.h>
int main()
{
    FILE *fp;
    int arr[10], i, pos, num;
    long location;
    fp = fopen("numbers.dat", "wb");
    if (fp == NULL)
    {
        printf("Unable to create file!");
        return 1;
    }
    printf("Enter 10 integers:\n");
    for (i = 0; i < 10; i++)
    {
        scanf("%d", &arr[i]);
    }
    if (fwrite(arr, sizeof(int), 10, fp) != 10)
    {
        printf("Error writing file!");
        fclose(fp);
        return 1;
    }
    fclose(fp);
    fp = fopen("numbers.dat", "rb");
    if (fp == NULL)
    {
        printf("Unable to open file!");
        return 1;
    }
    printf("Enter position (1-10): ");
    scanf("%d", &pos);
    if (pos < 1 || pos > 10)
    {
        printf("Invalid position!");
        fclose(fp);
        return 1;
    }
    rewind(fp);
    location = (long)(pos - 1) * sizeof(int);
    if (fseek(fp, location, SEEK_SET) != 0)
    {
        printf("Error moving file pointer!");
        fclose(fp);
        return 1;
    }
    printf("Current position = %ld\n", ftell(fp));
    if (fread(&num, sizeof(int), 1, fp) == 1)
        printf("Integer at position %d = %d\n", pos, num);
    else
        printf("Error reading integer!");
    fclose(fp);
    return 0;
}