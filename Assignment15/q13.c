#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Student
{
    int id;
    char name[50];
    int age;
    char gender[20];
    float marks;
    float attendance;
};
int main()
{
    FILE *fp;
    struct Student s, highest;
    char line[200];
    int count = 0;
    float sumMarks = 0, sumAttendance = 0;
    float maxMarks = -1, minMarks = 101;
    fp = fopen("students.csv", "r");
    if (fp == NULL)
    {
        printf("Unable to open CSV file!");
        return 1;
    }
    fgets(line, sizeof(line), fp);
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (sscanf(line, "%d,%49[^,],%d,%19[^,],%f,%f",  &s.id, s.name, &s.age, s.gender, &s.marks, &s.attendance) != 6)
        {
            printf("Invalid record skipped!\n");
            continue;
        }
        count++;
        sumMarks += s.marks;
        sumAttendance += s.attendance;
        if (s.marks > maxMarks)
        {
            maxMarks = s.marks;
            highest = s;
        }
        if (s.marks < minMarks)
            minMarks = s.marks;
    }
    if (ferror(fp))
    {
        printf("Error reading CSV file!");
        fclose(fp);
        return 1;
    }
    fclose(fp);
    if (count == 0)
    {
        printf("No valid student records found!");
        return 0;
    }
    printf("\nTotal Records = %d\n", count);
    printf("Average Marks = %.2f\n", sumMarks / count);
    printf("Highest Marks = %.2f\n", maxMarks);
    printf("Lowest Marks = %.2f\n", minMarks);
    printf("Average Attendance = %.2f\n", sumAttendance / count);
    printf("\nStudent with Highest Marks:\n");
    printf("ID = %d\n", highest.id);
    printf("Name = %s\n", highest.name);
    printf("Age = %d\n", highest.age);
    printf("Gender = %s\n", highest.gender);
    printf("Marks = %.2f\n", highest.marks);
    printf("Attendance = %.2f\n", highest.attendance);
    return 0;
}