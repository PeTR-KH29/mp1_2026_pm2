#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <errno.h>

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void puzyrok_std(int A[], int dlina, int* hod) {
    for (int i = 0; i < dlina - 1; i++) {
        for (int j = 0; j < dlina - 1 - i; j++) {
            (*hod)++;
            if (A[j] > A[j + 1]) {
                swap(&A[j], &A[j + 1]);
            }
        }
    }
}

void puzyrok_plus(int A[], int dlina, int* hod) {
    int swapped = 0;
    int left = 0;
    int right = dlina - 1;
    int i = 0;

    while (left < right&& swapped == 0) {
        swapped = 1;
        if (i % 2 == 0) {
            for (int j = left; j < right; j++) {
                (*hod)++;
                if (A[j] > A[j + 1]) {
                    swap(&A[j], &A[j + 1]);
                    swapped = 0;
                }
            }
            right--;
        }
        else {
            for (int j = right; j > left; j--) {
                (*hod)++;
                if (A[j] < A[j - 1]) {
                    swap(&A[j], &A[j - 1]);
                    swapped = 0;
                }
            }
            left++;
        }
        i++;
    }
}

void sort_vstavki(int A[], int dlina, int* hod) {
    int val;
    for (int i = 1; i <= dlina - 1; i++) {
        val = A[i];
        int j = i - 1;
        while (j >= 0 && A[j] > val) {
            (*hod)++;
            A[j + 1] = A[j];
            j--;
        }
        A[j + 1] = val;
    }
}

void sort_vybor(int A[], int dlina, int* hod) {
    for (int i = 0; i < dlina; i++) {
        int min_r = i;
        for (int j = i + 1; j < dlina; j++) {
            if (A[j] < A[min_r]) {
                min_r = j;
            }
        }
        if (min_r != i) {
            swap(&A[i], &A[min_r]);
            (*hod)++;
        }
    }
}

void quick_sort_1_recursive(int A[], int low, int high, int* hod) {
    if (low < high) {
        int pivot = A[high];
        int i = (low - 1);

        for (int j = low; j < high; j++) {
            (*hod)++;
            if (A[j] < pivot) {
                i++;
                swap(&A[i], &A[j]);
            }
        }
        swap(&A[i + 1], &A[high]);
        int pi = i + 1;

        quick_sort_1_recursive(A, low, pi - 1, hod);
        quick_sort_1_recursive(A, pi + 1, high, hod);
    }
}

void quick_sort(int A[], int dlina, int* hod) {
    quick_sort_1_recursive(A, 0, dlina - 1, hod);
}



void quick_sort_2_recursive(int A[], int low, int high, int* hod) {
    if (low < high) {
        int mid_index = low + (high - low) / 2;
        swap(&A[mid_index], &A[high]);

        int pivot = A[high];
        int i = (low - 1);

        for (int j = low; j < high; j++) {
            (*hod)++;
            if (A[j] < pivot) {
                i++;
                swap(&A[i], &A[j]);
            }
        }
        swap(&A[i + 1], &A[high]);
        int pi = i + 1;

        quick_sort_2_recursive(A, low, pi - 1, hod);
        quick_sort_2_recursive(A, pi + 1, high, hod);
    }
}

void quick_sort_2(int A[], int dlina, int* hod) {
    quick_sort_2_recursive(A, 0, dlina - 1, hod);
}


void merge(int A[], int l, int m, int r, int* hod, int* L, int* R) {
    int n1 = m - l + 1;
    int n2 = r - m;

    for (int i = 0; i < n1; i++) L[i] = A[l + i];
    for (int j = 0; j < n2; j++) R[j] = A[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        (*hod)++;
        if (L[i] <= R[j]) {
            A[k] = L[i];
            i++;
        }
        else {
            A[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        A[k] = L[i];
        i++;
        k++;
    }
    while (j < n2) {
        A[k] = R[j];
        j++;
        k++;
    }
}

void merge_sort_recursive(int A[], int l, int r, int* hod, int* L, int* R) {
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_sort_recursive(A, l, m, hod, L, R);
        merge_sort_recursive(A, m + 1, r, hod, L, R);
        merge(A, l, m, r, hod, L, R);
    }
}

void merge_sort(int A[], int dlina, int* hod) {
    int* L = (int*)malloc(dlina * sizeof(int));
    int* R = (int*)malloc(dlina * sizeof(int));

    merge_sort_recursive(A, 0, dlina - 1, hod, L, R);

    free(L);
    free(R);
}


const char* get_sort_name(int pos) {
    switch (pos) {
    case 1: return "puzyrok std";
    case 2: return "puzyrok ++";
    case 3: return "sort_vybor";
    case 4: return "sort_vstavki";
    case 5: return "quick_sort";
    case 6: return "merge_sort";
    case 7: return "quick_sort_2";
    default: return "error";
    }
}

int main() {
    int vubor;
    int A[10000]; 
    int B[10000];
    int dlina = 0;
    int min, max;
    FILE* f;

    fopen_s(&f, "statistics.txt", "w");
    if (f == NULL) {
        printf("error: %d\n", errno);
        perror("statistics.txt");
        return 1;
    }
    fprintf(f, "===================================================================================================\n");
    fprintf(f, "| %-18s | %-15s | %-12s | %-16s | %-16s |\n", "Metod poiska", "Metod sort.", "Iterations", "Vremya sort.", "Vremya poiska");
    fprintf(f, "===================================================================================================\n");
    fclose(f);

    printf("Vyberete sposob vvoda:\n1)vruchnuy\n2)avto\n");
    scanf_s("%d", &vubor);

    if (vubor == 1) {
        do {
            printf("Vyberete dlinu massiva (1-10000):\n");
            scanf_s("%d", &dlina);
            if (dlina < 1 || dlina > 10000) printf("ERROR: nevernaya dlina!\n");
        } while (dlina < 1 || dlina > 10000);

        for (int i = 0; i < dlina; i++) {
            printf("VVedite element %d: ", i);
            scanf_s("%d", &A[i]);
        }
    }
    else if (vubor == 2) {
        do {
            printf("Vyberete dlinu massiva (1-10000):\n");
            scanf_s("%d", &dlina);
            if (dlina < 1 || dlina > 10000) printf("ERROR: nevernaya dlina!\n");
        } while (dlina < 1 || dlina > 10000);

        srand((unsigned int)time(NULL));
        printf("Vvedite minimum: ");
        scanf_s("%d", &min);
        printf("Vvedite maximum: ");
        scanf_s("%d", &max);
        if (min > max) {
            printf("ERROR: minimum > maximum!\n");
            return 1;
        }
        for (int i = 0; i < dlina; i++) {
            A[i] = rand() % (max - min + 1) + min;
        }
    }
    else {
        printf("ERROR: neverny vybor\n");
        return 1;
    }

    printf("Iskhodny massiv:\n");
    for (int i = 0; i < dlina; i++) printf("%d ", A[i]);
    printf("\n");

    int povtorim_li = 0;
    do {
        LARGE_INTEGER freq, start, finish;
        double time_sort = 0, time_search = 0;
        QueryPerformanceFrequency(&freq);

        int hod = 0;
        for (int i = 0; i < dlina; i++) B[i] = A[i];

        int number;
        printf("\nVyberete rezhim:\n 1) linear search (bez sortirovki)\n 2) binarny search (s sortirovkoy)\n CHISTAYa SORTIROVKA:\n 3) pusurek std\n 4) pusurek ++\n 5) vybor\n 6) vstavki\n 7) quick sort\n 8) merge sort\n 9) quick sort 2\n");
        scanf_s("%d", &number);

        switch (number) {
        case 1: {
            printf("Vuberete chislo dlya poiska: ");
            int val, index = -1;
            scanf_s("%d", &val);

            QueryPerformanceCounter(&start);
            for (int i = 0; i < dlina; i++) {
                hod++;
                if (A[i] == val) { index = i; break; }
            }
            QueryPerformanceCounter(&finish);
            time_search = (double)(finish.QuadPart - start.QuadPart) / (double)freq.QuadPart;

            if (index == -1) printf("element ne nayden\n");
            else printf("Element nayden, index: %d\n", index);
            printf("Iterations: %d, Vremya: %.8f s\n", hod, time_search);

            fopen_s(&f, "statistics.txt", "a");
            fprintf(f, "| %-18s | %-15s | %-12d | %-16s | %14.8f s |\n", "Linear search", "Bez sortirovki", hod, "---", time_search);
            fprintf(f, "---------------------------------------------------------------------------------------------------\n");
            fclose(f);
            break;
        }
        case 2: {
            printf("\nVyberete metod sortirovki:\n [1] pusurek std\n [2] pusurek ++\n [3] vybor\n [4] vstavki\n [5] quick sort\n [6] merge sort\n [7] quick sort2\n");
            int pos;
            scanf_s("%d", &pos);

            QueryPerformanceCounter(&start);
            switch (pos) {
            case 1: puzyrok_std(B, dlina, &hod); break;
            case 2: puzyrok_plus(B, dlina, &hod); break;
            case 3: sort_vybor(B, dlina, &hod); break;
            case 4: sort_vstavki(B, dlina, &hod); break;
            case 5: quick_sort(B, dlina, &hod); break;
            case 6: merge_sort(B, dlina, &hod); break;
            case 7: quick_sort_2(B, dlina, &hod); break;
            }
            QueryPerformanceCounter(&finish);
            time_sort = (double)(finish.QuadPart - start.QuadPart) / (double)freq.QuadPart;

            printf("Otsortirovannyy massiv:\n");
            for (int i = 0; i < dlina; i++) printf("%d ", B[i]);
            printf("\n");

            printf("Vuberete chislo dlya poiska: ");
            int val, index = -1;
            scanf_s("%d", &val);

            int l = 0, r = dlina - 1;
            QueryPerformanceCounter(&start);
            while (l <= r && index == -1) {
                int mid = l + (r - l) / 2;
                hod++;
                if (B[mid] > val) r = mid - 1;
                else if (B[mid] < val) l = mid + 1;
                else index = mid;
            }
            QueryPerformanceCounter(&finish);
            time_search = (double)(finish.QuadPart - start.QuadPart) / (double)freq.QuadPart;

            if (index == -1) printf("ne nashli\n");
            else printf("nashli pod index: %d\n", index);
            printf("Total iterations: %d\nVremya sort: %.8f s\nVremya poiska: %.8f s\n", hod, time_sort, time_search);

            fopen_s(&f, "statistics.txt", "a");
            fprintf(f, "| %-18s | %-15s | %-12d | %14.8f s | %14.8f s |\n", "Binarny search", get_sort_name(pos), hod, time_sort, time_search);
            fprintf(f, "---------------------------------------------------------------------------------------------------\n");
            fclose(f);
            break;
        }
        case 3: case 4: case 5: case 6: case 7: case 8: case 9: {
            int algorithm = number - 2;
            QueryPerformanceCounter(&start);
            switch (algorithm) {
            case 1: puzyrok_std(B, dlina, &hod); break;
            case 2: puzyrok_plus(B, dlina, &hod); break;
            case 3: sort_vybor(B, dlina, &hod); break;
            case 4: sort_vstavki(B, dlina, &hod); break;
            case 5: quick_sort(B, dlina, &hod); break;
            case 6: merge_sort(B, dlina, &hod); break;
            case 7: quick_sort_2(B, dlina, &hod); break;
            }
            QueryPerformanceCounter(&finish);
            time_sort = (double)(finish.QuadPart - start.QuadPart) / (double)freq.QuadPart;
            printf("Otsortirovannyy massiv:\n");
            for (int i = 0; i < dlina; i++) printf("%d ", B[i]);
            printf("\nIterations: %d, Vremya sortirovki: %.8f s\n", hod, time_sort);
            fopen_s(&f, "statistics.txt", "a");
            fprintf(f, "| %-18s | %-15s | %-12d | %14.8f s | %-16s |\n", "-------", get_sort_name(algorithm), hod, time_sort, "---");
            fprintf(f, "---------------------------------------------------------------------------------------------------\n");
            fclose(f);
            break;
        }
        default:
            printf("ERROR: Neverny vybor\n");
            break;
        }
        printf("\nHotite poprobovat eshche raz?\n 1) Da\n 2) Net (vyhod)\n");
        scanf_s("%d", &povtorim_li);
    } while (povtorim_li != 2);
    return 0;
}