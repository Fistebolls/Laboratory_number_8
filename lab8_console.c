#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>
#include <locale.h>

#define MAX_N 8
#define MAX_M 10

int arr[MAX_N][MAX_M] = {
	{ 0,  1,  222,  3},
	{10, 11, 12, 13},
	{20, 21, 22, 23}
};
int n = 3;
int m = 4;


void print() {
	printf("!!!! print() !!!!\n");
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			printf("%3d ", arr[i][j]);
		}
		printf("\n");
	}
}

void fillIx10() {
	printf("!!!! fillIx10() !!!!\n");
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			arr[i][j] = i * 10 + j;
		}
	}
}

void fillZero() {
	printf("!!!! fillZero() !!!!\n");
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			arr[i][j] = 0;
		}
	}
}

void randFill0_9() {
	printf("!!!! randFill0_9() !!!!\n");
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			arr[i][j] = rand() % 10;
		}
	}
}

void findMin() {
	printf("!!!! findMin() !!!!\n");
	int min = arr[0][0];
	int iMin = 0;
	int jMin = 0;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			if (arr[i][j] < min) {
				min = arr[i][j];
				iMin = i;
				jMin = j;
			}
		}
	}
	printf("min = %d\n", min);
	printf("imin = %d\n", iMin);
	printf("jmin = %d\n", jMin);
}

void deleteRow(int delRow) {
	printf("!!!! deleteRow(%d) !!!!\n", delRow);
	for (int i = delRow; i < n - 1; i++) {
		for (int j = 0; j < m; j++) {
			arr[i][j] = arr[i + 1][j];
		}
	}
	n--;
}

void addColumn0() {
	printf("!!!! addColumn0() !!!!\n");

	if (m < MAX_M) {
		for (int i = 0; i < n; i++) {
			arr[i][m] = 0;
		}
		m++;
	}

}

void save() {
	// Выходной файл
	FILE* fout = fopen("C:\\Users\\user\\Desktop\\pp\\cahe\\arr1.txt", "wt");
	if (fout == NULL) {
		printf("Выходной файл не создался");
		return;
	}

	fprintf(fout, "%d ", n);
	fprintf(fout, "%d\n", m);
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			fprintf(fout, "%d ", arr[i][j]);
		}
		fprintf(fout, "\n");
	}

	fclose(fout);
}

void load() {

	FILE* fin = fopen("C:\\Users\\user\\Desktop\\pp\\cahe\\arr1.txt", "rt");
	if (fin == NULL) {
		printf("Входной файл не найден");
		return;
	}
	
	fscanf(fin, "%d", &n);
	fscanf(fin, "%d", &m);

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			fscanf(fin, "%d", &arr[i][j]);
		}
	}

	fclose(fin);
}

void oddX10(){
    printf("!!!! oddX10() !!!!\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (arr[i][j] % 2 != 0) {
                arr[i][j] *= 10;
            }
        }
    }

}

void multipleOf10(){
    printf("!!!! multipleOf10() !!!!\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (arr[i][j] % 10 == 0) {
                arr[i][j] /= 10;
            }
        }
    }
}


int main() {
	char *locale = setlocale(LC_ALL, "");

	int item;
	do {
		printf("\n");
		print();
        printf("------------------------------\n");
		printf("Выберите нужную вам операцию:\n");
		printf("1: Заполнение значениями i * 10 + j\n");
		printf("2: Заполнение значениями 0\n");
		printf("3: Заполнение случайными значениями\n");
        printf("4: Все нечётные увеличить в 10 раз\n");
        printf("5: Все кратные 10 уменьшить в 10 раз\n");
        printf("5: Ввод массива с клавиатуры\n");
        printf("6: Сохранение массива в файл\n");
        printf("7: Загрузка массиваа из файла\n");
        printf("8: Удалить заданную строку из массива\n");
        printf("9: Продублировать столбец массива\n");
        printf("10: все элементы, стоящие ниже и левее максимального элемента,");
        printf("заменить на среднее арифметическое минимального и максимального элементов ");
        printf("последнего столбца.\n");
        printf("11: Удалить строки с чётными элементами\n");
		printf("\n");
		printf("-1: Выйти из программы\n");
		printf("Выбранная операция >>>>>> ");

		scanf_s("%d", &item);

        switch (item) {
            case 1:
                fillIx10();
                break;

            case 2:
                fillZero();
                break;

            case 3:
                randFill0_9();
                break;

            case 4:
                oddX10();
                break;

            case 5:
                multipleOf10();
                break;
            
            case 6:
                multipleOf10();
                break;
            
            case 7:
                multipleOf10();
                break;

        } 
	} while (item != -1);
    system("pause");
    return 0;
}
