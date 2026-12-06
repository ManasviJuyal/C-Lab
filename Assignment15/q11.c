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
    int searchRoll, found = 0;
    float newMarks;
    fp = fopen("students.dat", "rb+");
    if (fp == NULL)
    {
        printf("Unable to open file!");
        return 1;
    }
    printf("Enter roll number to update: ");
    scanf("%d", &searchRoll);
    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.roll == searchRoll)
        {
            printf("Current marks = %.2f\n", s.marks);
            printf("Enter new marks: ");
            scanf("%f", &newMarks);
            s.marks = newMarks;
            if (fseek(fp, -(long)sizeof(s), SEEK_CUR) != 0)
            {
                printf("Error moving file pointer!");
                fclose(fp);
                return 1;
            }
            if (fwrite(&s, sizeof(s), 1, fp) != 1)
            {
                printf("Error updating record!");
                fclose(fp);
                return 1;
            }
            found = 1;
            printf("Record updated successfully!");
            break;
        }}
    if (ferror(fp))
        printf("Error reading file!");
    else if (!found)
        printf("Student record not found!");
    fclose(fp);
    return 0;
}