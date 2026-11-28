/*
 * CodeAlpha C Programming Internship
 * Task 2: Matrix Operations (Addition, Multiplication, Transpose)
 * Uses functions and 2D arrays.
 */
#include <stdio.h>

#define MAX 10

void inputMatrix(int m[MAX][MAX], int r, int c, const char *name);
void displayMatrix(int m[MAX][MAX], int r, int c);
void addMatrix(int a[MAX][MAX], int b[MAX][MAX], int res[MAX][MAX], int r, int c);
void multiplyMatrix(int a[MAX][MAX], int b[MAX][MAX], int res[MAX][MAX],
                    int r1, int c1, int c2);
void transposeMatrix(int a[MAX][MAX], int res[MAX][MAX], int r, int c);
int  readDimensions(int *r, int *c, const char *name);

int main(void)
{
    int a[MAX][MAX], b[MAX][MAX], res[MAX][MAX];
    int r1, c1, r2, c2, choice;

    do
    {
        printf("\n===== Matrix Operations =====\n");
        printf("1. Matrix Addition\n");
        printf("2. Matrix Multiplication\n");
        printf("3. Transpose\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = 0;
        }

        switch (choice)
        {
            case 1:
                if (!readDimensions(&r1, &c1, "matrices")) break;
                inputMatrix(a, r1, c1, "A");
                inputMatrix(b, r1, c1, "B");
                addMatrix(a, b, res, r1, c1);
                printf("\nA + B =\n");
                displayMatrix(res, r1, c1);
                break;

            case 2:
                if (!readDimensions(&r1, &c1, "first matrix (A)")) break;
                if (!readDimensions(&r2, &c2, "second matrix (B)")) break;
                if (c1 != r2) {
                    printf("Error: columns of A (%d) must equal rows of B (%d).\n", c1, r2);
                    break;
                }
                inputMatrix(a, r1, c1, "A");
                inputMatrix(b, r2, c2, "B");
                multiplyMatrix(a, b, res, r1, c1, c2);
                printf("\nA x B =\n");
                displayMatrix(res, r1, c2);
                break;

            case 3:
                if (!readDimensions(&r1, &c1, "matrix")) break;
                inputMatrix(a, r1, c1, "A");
                transposeMatrix(a, res, r1, c1);
                printf("\nTranspose of A =\n");
                displayMatrix(res, c1, r1);
                break;

            case 4:
                printf("Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 4);

    return 0;
}

/* Reads and validates rows and columns */
int readDimensions(int *r, int *c, const char *name)
{
    printf("Enter rows and columns of %s (max %d): ", name, MAX);
    if (scanf("%d %d", r, c) != 2 || *r < 1 || *c < 1 || *r > MAX || *c > MAX) {
        printf("Invalid dimensions.\n");
        while (getchar() != '\n');
        return 0;
    }
    return 1;
}

void inputMatrix(int m[MAX][MAX], int r, int c, const char *name)
{
    printf("Enter elements of matrix %s (%dx%d):\n", name, r, c);
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) {
            printf("  %s[%d][%d] = ", name, i, j);
            scanf("%d", &m[i][j]);
        }
}

void displayMatrix(int m[MAX][MAX], int r, int c)
{
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++)
            printf("%6d", m[i][j]);
        printf("\n");
    }
}

void addMatrix(int a[MAX][MAX], int b[MAX][MAX], int res[MAX][MAX], int r, int c)
{
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            res[i][j] = a[i][j] + b[i][j];
}

void multiplyMatrix(int a[MAX][MAX], int b[MAX][MAX], int res[MAX][MAX],
                    int r1, int c1, int c2)
{
    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c2; j++) {
            res[i][j] = 0;
            for (int k = 0; k < c1; k++)
                res[i][j] += a[i][k] * b[k][j];
        }
}

void transposeMatrix(int a[MAX][MAX], int res[MAX][MAX], int r, int c)
{
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            res[j][i] = a[i][j];
}