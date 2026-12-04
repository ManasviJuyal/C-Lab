#include <stdio.h>
int main()
{
    FILE *fp;
    int n, i, roll, ch;
    char name[50];
    float marks;
    fp = fopen("students.txt", "a");
    if (fp == NULL){
        printf("Unable to open file!");
        return 1; }
    printf("Enter number of students: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++){
        printf("\nEnter roll number: ");
        scanf("%d", &roll);
        printf("Enter name: ");
        scanf(" %49[^\n]", name);
        printf("Enter marks: ");
        scanf("%f", &marks);
        if (fprintf(fp, "%d %s %.2f\n", roll, name, marks) < 0){
            printf("Error writing file!");
            fclose(fp);
            return 1;}}
    fclose(fp);
    fp = fopen("students.txt", "r");
    if (fp == NULL){
        printf("Unable to read file!");
        return 1; }
    printf("\nComplete Student Records:\n");
    while ((ch = fgetc(fp)) != EOF)
        putchar(ch);
    if (ferror(fp))
        printf("\nError reading file!");
    fclose(fp);
    return 0;
}