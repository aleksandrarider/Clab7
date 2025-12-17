#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int isPerfect(int num) {
    if (num <= 1) return 0; 
    int sum = 1; 
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) {
            sum += i;
            if (i != num / i) {
                sum += num / i;
            }
        }
    }
    return sum == num;
}


void inputMatrix(int* matrix, int rows, int cols) {
    printf("Enter elements of matrix %d x %d:\n", rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            // Используем арифметику указателей для доступа к элементу [i][j]
            // matrix[i*cols + j] эквивалентно matrix[i][j]
            *(matrix + i * cols + j) = rand() % 1000 - 1;
        }
    }
}

// Функция вывода матрицы через указатель
void printMatrix(int* matrix, int rows, int cols) {
    printf("Matrix %d x %d:\n", rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%4d", *(matrix + i * cols + j));
        }
        printf("\n");
    }
}

// Функция замены совершенных чисел на нули через указатель
void replacePerfectNumbers(int* matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int* element = matrix + i * cols + j;
            if (isPerfect(*element)) {
                *element = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    const int rowsA = 10, colsA = 15;
    const int rowsB = 15, colsB = 10;

    // Выделяем память для матриц
    int* A = (int*)malloc(rowsA * colsA * sizeof(int));
    int* B = (int*)malloc(rowsB * colsB * sizeof(int));

    if (A == NULL || B == NULL) {
        printf("Memory allocation error!\n");
        return 1;
    }

    printf("=== Matrix A (%dx%d) ===\n", rowsA, colsA);
    inputMatrix(A, rowsA, colsA);

    printf("\n=== Matrix B (%dx%d) ===\n", rowsB, colsB);
    inputMatrix(B, rowsB, colsB);

    // Вывод исходных матриц
    printf("\n=== Original matrices ===\n");
    printf("\nMatrix A:\n");
    printMatrix(A, rowsA, colsA);
    printf("\nMatrix B:\n");
    printMatrix(B, rowsB, colsB);

    // Обработка матриц
    replacePerfectNumbers(A, rowsA, colsA);
    replacePerfectNumbers(B, rowsB, colsB);

    // Вывод результатов
    printf("\n=== Matrices after replacing perfect numbers with 0 ===\n");
    printf("\nMatrix A:\n");
    printMatrix(A, rowsA, colsA);
    printf("\nMatrix B:\n");
    printMatrix(B, rowsB, colsB);

    // Освобождаем память
    free(A);
    free(B);

    return 0;
}