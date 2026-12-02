#include <stdio.h>
#include <stdlib.h>
struct Student 
{
    int roll;
    char name[50];
    float marks;
};
int main() 
{
    int n, i, maxIndex = 0;
    printf("Enter number of students: ");
    scanf("%d", &n);
    struct Student *s;
    s = (struct Student *)malloc(n * sizeof(struct Student));
    if (s == NULL)
     {
        printf("Memory allocation failed!");
        return 1;
    }
    for (i = 0; i < n; i++) 
    {
        printf("\nEnter details of student %d\n", i + 1);

        printf("Enter roll number: ");
        scanf("%d", &s[i].roll);
        printf("Enter name: ");
        scanf(" %49[^\n]", s[i].name);
        printf("Enter marks: ");
        scanf("%f", &s[i].marks);
    }
    printf("\nStudent Details\n");
    for (i = 0; i < n; i++) 
    {
        printf("\nRoll Number: %d", s[i].roll);
        printf("\nName: %s", s[i].name);
        printf("\nMarks: %.2f\n", s[i].marks);

        if (s[i].marks > s[maxIndex].marks) 
        {
            maxIndex = i;
        }
    }
    printf("\n--- Student with Highest Marks ---\n");
    printf("Roll Number: %d\n", s[maxIndex].roll);
    printf("Name: %s\n", s[maxIndex].name);
    printf("Marks: %.2f\n", s[maxIndex].marks);
    free(s);
    return 0;
}