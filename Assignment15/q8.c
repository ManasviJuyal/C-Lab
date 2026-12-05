#include <stdio.h>
struct Student
{
    int roll;
    char name[50];
    float marks;
};
int main()
{
    FILE *fp;
    struct Student s;
    int i;
    fp = fopen("students.dat", "wb");
    if (fp == NULL)
    {
        printf("Unable to create file!");
        return 1;
    }
    for (i = 0; i < 5; i++)
    {
        printf("\nEnter student %d details:\n", i + 1);
        printf("Roll number: ");
        scanf("%d", &s.roll);
        printf("Name: ");
        scanf(" %49[^\n]", s.name);
        printf("Marks: ");
        scanf("%f", &s.marks);
        if (fwrite(&s, sizeof(s), 1, fp) != 1)
        {
            printf("Error writing record!");
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    fp = fopen("students.dat", "rb");
    if (fp == NULL)
    {
        printf("Unable to open file!");
        return 1;
    }
    printf("\nStudent Records:\n");
    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        printf("\nRoll = %d", s.roll);
        printf("\nName = %s", s.name);
        printf("\nMarks = %.2f\n", s.marks);
    }
    if (ferror(fp))
        printf("Error reading file!");
    fclose(fp);
    return 0;
}