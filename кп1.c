#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>
int zapMat(int** matrix, int n, int vibor) {
	switch (vibor) {
	case 1:
		for (int i = 0;i < n;i++) {
			for (int c = 0;c < n;c++) {
				printf("matrix[%d][%d]=", i, c);
				scanf("%d", &matrix[i][c]);
			}
		}
		break;
	case 2:
		for (int i = 0;i < n;i++) {
			for (int c = 0;c < n;c++)
				matrix[i][c] = rand() % 101 - 50;
		}
		break;
	default:
		printf("Ошибка");
		for (int i = 0; i < n;i++) {
			free(matrix[i]);
		}
		free(matrix);
		matrix = NULL;
		return 0;
	}
	return zapMat;
}

int oper(int** matrix, int n, int k, int* matres) {
	int ct = 0, j = 0, sum = 0;
	for (int i = 0;i < n;i++,sum=0,j=0) {
		for (int c = 0;c < n;c++) {
			if (matrix[i][c] > 0) {
				j++;
			}
			else {
				break;
			}
		}
		if (j >= k) {
			for (int c = 0;c < n;c++) {
				sum += matrix[i][c];
			}
			matres[ct] = sum;
			ct++;
		}
	}
	return oper;
}
void print(int** matrix, int n, int* matres,int vibor1) {
	switch (vibor1) {
	case 1:
		printf("Исходная матрица\n");
		for (int i = 0;i < n;i++) {
			for (int c = 0;c < n;c++)
				printf("%d\t", matrix[i][c]);
			printf("\n");
		}
		break;
	case 2:
		printf("Результат:\n");
		for (int i = 0;i < n;i++) {
			printf("%d ", matres[i]);
		}
		break;
	case 3:
		printf("Исходная матрица и результат\n");
		for (int i = 0;i < n;i++) {
			for (int c = 0;c < n;c++)
				printf("%d\t", matrix[i][c]);
			printf("\n");
		}
		printf("Результат:\n");
		for (int i = 0;i < n;i++) {
			printf("%d\t", matres[i]);
		}
		break;
	}
}
int main() {
	setlocale(LC_ALL, ".UTF8");
	int n, k, vibor, vibor1, conez;
	srand(time(NULL));
	printf("*************************************************************\n");
	printf("*                                                           *\n");
	printf("*              Курсовой проект по дисциплине:               *\n");
	printf("*         Основы программирования и алгромитизации          *\n");
	printf("*            Тема: Обработка квадратной матрицы             *\n");
	printf("*     Выполнил: Силкин Кирилл Эдуардович,группа бОТИ-262    *\n");
	printf("*                                                           *\n");
	printf("*************************************************************\n");
	while (1) {
		printf("Введите порядок матрицы (n):");
		scanf("%d", &n);
		printf("Введите кол-во положительных чисел в начале (к):");
		scanf("%d", &k);
		printf("\t\t\t\t\tВыберите способ заполнения:\n");
		printf("1 - Ввод с клавиатуры\n");
		printf("2 - Случайная генерация\n");
		printf("Ваш выбор:");
		scanf("%d", &vibor);
		int** matrix = (int**)malloc(n * sizeof(int*));
		if (matrix == NULL) {
			printf("Ошибка\n");
			return 1;
		}
		for (int i = 0; i < n; i++) {
			matrix[i] = (int*)malloc(n * sizeof(int));
			if (matrix[i] == NULL) {
				printf("Ошибка\n");
				for (int m = 0; m < i; m++) {
					free(matrix[m]);
				}
				free(matrix);
				return 1;
			}
		}
		zapMat(matrix, n, vibor);
		int* matres = (int*)calloc(n, sizeof(int));
		if (matres == NULL) {
			printf("Ошибка\n");
			for (int i = 0; i < n; i++) {
				free(matrix[i]);
			}
			free(matrix);
			matres = NULL;
			return 1;
		}
		oper(matrix, n, k, matres);
		printf("\t\t\t\t\tКак вы хотите видеть результат?\n");
		printf("1 - Только исходную матрицу\n");
		printf("2 - Только результат\n");
		printf("3 - Все вместе\n");
		scanf("%d", &vibor1);
		print(matrix, n, matres, vibor1);
		free(matres);
		matres = NULL;
		for (int i = 0; i < n;i++) {
			free(matrix[i]);
		}
		free(matrix);
		matrix = NULL;
		printf("\n\t\t\tЖелаете закончить работу или начать заново?\n");
		printf("1 - Начать заново\n");
		printf("2 - Закончить работу\n");
		printf("Ваш выбор ");
		if (scanf("%d", &conez) < 1 || conez == 2) {
			printf("Завершение работы....");
			break;
		}
	}
	return 0;
}