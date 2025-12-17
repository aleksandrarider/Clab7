#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS_X 9
#define COLS_X 6
#define SIZE_A 60

void fillArrayRandom(int* arr, int size) {
	for (int i = 0; i < size; i++) {
		arr[i] = (rand() % 201) - 100;
	}
}

void fillMatrixRandom(int* matrix, int rows, int cols) {
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			matrix[i * cols + j] = (rand() % 201) - 100;
		}
	}
}

void printArray(const char* name, int* arr, int size) {
	printf("Array %s [%d elements]:\n", name, size);
	for (int i = 0; i < size; i++) {
		printf("%5d", arr[i]);
		if ((i + 1) % 10 == 0) printf("\n");
	}
	printf("\n");
}

void printMatrix(const char* name, int* matrix, int rows, int cols) {
	printf("Matrix %s [%d x %d]:\n", name, rows, cols);
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			printf("%5d", matrix[i * cols + j]);
		}
		printf("\n");
	}
	printf("\n");
}

void calculateSums(int* arr1, int size1, int* matrix, int rows, int cols, double* s1, double* s2) {
	double sum_pos = 0.0;
	double sum_neg = 0.0;

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			int element = matrix[i * cols + j];
			if (element > 0) {
				sum_pos += element;
			}
		}
	}
	for (int i = 0; i < size1; i++) {
		if (arr1[i] < 0) {
			sum_neg += arr1[i];
		}
	}
	*s1 = sum_pos;
	*s2 = sum_neg;
}

int main() {
	srand(time(NULL));
	int X[ROWS_X][COLS_X];
	int A[SIZE_A];

	fillMatrixRandom((int*)X, ROWS_X, COLS_X);
	fillArrayRandom(A, SIZE_A);

	printf("====Initial Data====\n\n");
	printMatrix("X (9x6)", (int*)X, ROWS_X, COLS_X);
	printArray("A(60)", A, SIZE_A);

	double S1, S2;
	calculateSums(A, SIZE_A, (int*)X, ROWS_X, COLS_X, &S1, &S2);

	printf("=== Calculation Results ===\n");
	printf("S1 (sum of positive elements in matrix X) = %.2f\n", S1);
	printf("S2 (sum of negative elements in array A) = %.2f\n", S2);
	printf("Number of positive elements in X counted: %.0f\n", S1 > 0 ? S1 : 0); // Для информации
	printf("Number of negative elements in A counted: %.0f\n", S2 < 0 ? -S2 : 0); // Для информации

	// Вычисление Z
	if (S2 != 0) { // Проверка, чтобы избежать деления на ноль
		double Z = (S1 + S2) / 2.0;
		printf("\n=== Final Result ===\n");
		printf("Z = (S1 + S2) / 2 = (%.2f + %.2f) / 2 = %.2f\n", S1, S2, Z);
	}
	else {
		printf("\nWarning: S2 = 0, calculation may not be meaningful\n");
		double Z = (S1 + S2) / 2.0;
		printf("Z = (S1 + S2) / 2 = %.2f\n", Z);
	}
}

