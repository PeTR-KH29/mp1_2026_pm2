#include<stdio.h>
#include <stdlib.h> 
#include <time.h>   

void generate(int** matrix, int n) {
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			matrix[i][j] = rand() % 100;
		}
	}
}

int** malloc2d(int n1) {
	
	int** matrix = (int**)malloc(n1 * sizeof(int*));
	for (int i = 0; i < n1; i++) {
		matrix[i] = (int*)malloc(n1 * sizeof(int));
	}

	return matrix;
}

void myfree(int*** matrix, int n1) {
	for (int x = 0;x < n1;x++) { free((*matrix)[x]); }
	free(*matrix);
}
 
int main() {
	srand(time(NULL));
	printf("What problem are we solving ?");
	int zadaha;
	scanf_s("%d", &zadaha);
	switch (zadaha) {
	case 1: {
		printf("Specify the dimensions of the matrix - N: \n");
		int n;
		scanf_s("%d", &n);
		int** matrix = (int**)malloc(n * sizeof(int*));
		for (int i = 0; i < n; i++) {
			matrix[i] = (int*)malloc(n * sizeof(int));;
			for (int j = 0; j < n; j++) {
				matrix[i][j] = rand() % 100;
				printf("%d ", matrix[i][j]); // печать проверка 
			}
			printf("\n");
		}
		printf("\n");
		int min_row = 0;
		int chislo = matrix[0][0];
		for (int row = 0;row < n;row++) {
			if (matrix[row][row] < chislo) {
				chislo = matrix[row][row];
				min_row = row;
			}
		}
		for (int cycle = 0; cycle < n / 2; cycle++) {
			int t = matrix[min_row][cycle];
			matrix[min_row][cycle] = matrix[min_row][n - 1 - cycle];
			matrix[min_row][n - 1 - cycle] = t;
		}
		for (int i = 0;i < n;i++) {
			for (int j = 0;j < n;j++) {
				printf("%d ", matrix[i][j]); // печать проверка 
			}
			printf("\n");
		}
		// Освобождение памяти
		for (int x = 0;x < n;x++) {
			free(matrix[x]);
		}
		free(matrix);
		break;
	}
	case 2: {
		printf("Specify the dimensions of the matrix - N: \n");
		int n1;
		scanf_s("%d", &n1);
		printf("-----------\n");
		printf("MATRIX\n");
		int** matrix = malloc2d(n1);
		generate(matrix, n1);
		for (int i = 0;i < n1;i++) {
			for (int j = 0;j < n1;j++) {
				printf("%d ", matrix[i][j]); // печать проверка 
			}
			printf("\n");
		}
		printf("-----------\n");
		printf("VECTOR\n");
		// создаем вектор
		int* vector = (int**)malloc(n1 * sizeof(int*));
		for (int u = 0;u < n1;u++) {
			vector[u] = rand() % 100;
			printf("%d\n", vector[u]);
		}
		// умножение  
		int* result = (int*)malloc(n1 * sizeof(int));
		printf("\nResult vector:\n");
		for (int i = 0; i < n1; i++) {
			result[i] = 0;
			for (int j = 0; j < n1; j++) {
				result[i] += matrix[i][j] * vector[j];
			}
			printf("%d\n", result[i]);
		}
		// Освобождение памяти
		myfree(&matrix, n1);
		free(vector);
		free(result);
		break;
	}
	}
	return 0;

}