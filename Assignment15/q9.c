#include <stdio.h>
struct Employee
{
    int id;
    char name[50];
    char department[50];
    float salary;
};
int main()
{
    FILE *fp;
    struct Employee e;
    int n, i;
    fp = fopen("employees.dat", "ab");
    if (fp == NULL)
    {
        printf("Unable to open file!");
        return 1;
    }
    printf("Enter number of employees: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++)
    {
        printf("\nEnter employee ID: ");
        scanf("%d", &e.id);
        printf("Enter name: ");
        scanf(" %49[^\n]", e.name);
        printf("Enter department: ");
        scanf(" %49[^\n]", e.department);
        printf("Enter salary: ");
        scanf("%f", &e.salary);
        if (fwrite(&e, sizeof(e), 1, fp) != 1)
        {
            printf("Error writing record!");
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    fp = fopen("employees.dat", "rb");
    if (fp == NULL)
    {
        printf("Unable to read file!");
        return 1;
    }
    printf("\nAll Employee Records:\n");
    while (fread(&e, sizeof(e), 1, fp) == 1)
    {
        printf("\nID = %d", e.id);
        printf("\nName = %s", e.name);
        printf("\nDepartment = %s", e.department);
        printf("\nSalary = %.2f\n", e.salary);
    }
    if (ferror(fp))
        printf("Error reading file!");
    fclose(fp);
    return 0;
}