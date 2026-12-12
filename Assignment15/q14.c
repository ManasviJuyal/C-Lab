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
    FILE *fp, *out, *report;
    struct Student s;
    int ids[1000], count = 0;
    int original = 0, duplicate = 0;
    int invalid = 0, corrected = 0;
    int i, found, final = 0;
    float sum = 0, average;
    char line[200], *p;
    int missing[1000];
    struct Student records[1000];
    fp = fopen("students.csv", "r");
    if (fp == NULL)
    {
        printf("Unable to open input file!");
        return 1;
    }
    out = fopen("cleaned_students.csv", "w");
    if (out == NULL)
    {
        printf("Unable to create output file!");
        fclose(fp);
        return 1;
    }
    report = fopen("report.txt", "w");
    if (report == NULL)
    {
        printf("Unable to create report file!");
        fclose(fp);
        fclose(out);
        return 1;
    }
    fgets(line, sizeof(line), fp);
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (strspn(line, " \t\r\n") == strlen(line))
            continue;
        original++;
        p = strchr(line, '\n');
        if (p != NULL)
            *p = '\0';
        if (sscanf(line, "%d,%49[^,],%d,%19[^,],%f,%f", &s.id, s.name, &s.age, s.gender, &s.marks, &s.attendance) < 6)
        {
            char id[20], age[20], marks[30], attendance[30];
            if (sscanf(line, "%19[^,],%49[^,],%19[^,],%19[^,],%29[^,],%29s", id, s.name, age, s.gender, marks, attendance) != 6)
            {
                invalid++;
                continue;
            }
            s.id = atoi(id);
            s.age = atoi(age);
            s.marks = (marks[0] == '\0') ? -1 : atof(marks);
            s.attendance = (attendance[0] == '\0') ? -1 : atof(attendance);
        }
        found = 0;
        for (i = 0; i < count; i++)
        {
            if (ids[i] == s.id){
                found = 1;
                break;
            }}
        if (found){
            duplicate++;
            continue;
        }
        if (s.marks > 100 || s.marks < -1 || s.attendance > 100 || s.attendance < -1)
        {
            invalid++;
            continue;
        }
        ids[count] = s.id;
        records[count] = s;
        if (s.marks >= 0)
            sum += s.marks;
        else
            missing[count] = 1;
        if (s.marks < 0)
            missing[count] = 1;
        else
            missing[count] = 0;
        count++;
    }
    if (ferror(fp))
    {
        printf("Error reading input file!");
        fclose(fp);
        fclose(out);
        fclose(report);
        return 1;
    }
    average = 0;
    {
        int validMarks = 0;
        for (i = 0; i < count; i++)
        {
            if (!missing[i])
                validMarks++;
        }
        if (validMarks > 0)
            average = sum / validMarks;
    }
    fprintf(out, "ID,Name,Age,Gender,Marks,Attendance\n");
    for (i = 0; i < count; i++)
    {
        if (missing[i])
        {
            records[i].marks = average;
            corrected++;
        }
        if (fprintf(out, "%d,%s,%d,%s,%.2f,%.2f\n", records[i].id, records[i].name,
            records[i].age, records[i].gender, records[i].marks, records[i].attendance) < 0)
        {
            printf("Error writing cleaned file!");
            fclose(fp);
            fclose(out);
            fclose(report);
            return 1;
        }
        final++;
    }
    fprintf(report, "DATASET PREPROCESSING REPORT\n");
    fprintf(report, "Original Records = %d\n", original);
    fprintf(report, "Duplicate Records = %d\n", duplicate);
    fprintf(report, "Invalid Records = %d\n", invalid);
    fprintf(report, "Corrected Records = %d\n", corrected);
    fprintf(report, "Final Records = %d\n", final);
    fclose(fp);
    fclose(out);
    fclose(report);
    printf("\nDataset preprocessing completed!\n");
    printf("Original Records = %d\n", original);
    printf("Duplicate Records = %d\n", duplicate);
    printf("Invalid Records = %d\n", invalid);
    printf("Corrected Records = %d\n", corrected);
    printf("Final Records = %d\n", final);
    printf("\nCleaned data saved in cleaned_students.csv");
    printf("\nReport saved in report.txt");
    return 0;
}