#include <stdio.h>
#include <stdlib.h>
void allocateArray(int **p, int n) {
    int i;
    *p = (int *)malloc(n * sizeof(int));
    if (*p == NULL) {
        printf("Memory allocation failed!");
        return;
    }
    for (i = 0; i < n; i++) {
        (*p)[i] = (i + 1) * 10;
    }
}
int main() 
{
    int *arr = NULL;
    int n, i;
    printf("Enter the size of array: ");
    scanf("%d", &n);
    if (n <= 0) {
        printf("Invalid array size!");
        return 1;
    }
    allocateArray(&arr, n);
    if (arr == NULL) 
    {
        return 1;
    }
    printf("\nArray elements are:\n");
    for (i = 0; i < n; i++) 
    {
        printf("%d ", arr[i]);
    }
    free(arr);
    return 0;
}