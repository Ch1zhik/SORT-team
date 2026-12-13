#include "sort_3.h"
#include <stdlib.h>

// Сортировка выбором
Sorts selection_sort(int arr[], int n) {
    Sorts s = {0, 0};
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            s.sravneniya++;
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            int temp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
            s.perestavka++;
        }
    }
    return s;
}

// Сортировка вставками
Sorts insertion_sort(int arr[], int n) {
    Sorts s = {0, 0};
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            s.sravneniya++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                s.perestavka++;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
    }
    return s;
}

// Сортировка подсчётом
Sorts counting_sort(int arr[], int n) {
    Sorts s = {0, 0};
    if (n <= 1) return s;

    int min = arr[0], max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < min) min = arr[i];
        if (arr[i] > max) max = arr[i];
    }

    int range = max - min + 1;
    int *count = (int *)calloc(range, sizeof(int));
    if (!count) return s;

    for (int i = 0; i < n; i++) {
        count[arr[i] - min]++;
    }

    int idx = 0;
    for (int i = 0; i < range; i++) {
        while (count[i] > 0) {
            arr[idx++] = i + min;
            s.perestavka++;
            count[i]--;
        }
    }

    free(count);
    return s;
}

// Поразрядная сортировка
static void counting_sort_by_digit(int arr[], int n, int exp, Sorts *s) {
    int *output = (int *)malloc(n * sizeof(int));
    if (!output) return;

    int count[10] = {0};

    for (int i = 0; i < n; i++) {
        count[(arr[i] / exp) % 10]++;
    }

    for (int i = 1; i < 10; i++) {
        count[i] += count[i - 1];
    }

    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / exp) % 10;
        output[count[digit] - 1] = arr[i];
        count[digit]--;
    }

    for (int i = 0; i < n; i++) {
        arr[i] = output[i];
        s->perestavka++;
    }

    free(output);
}

Sorts radix_sort(int arr[], int n) {
    Sorts s = {0, 0};
    if (n <= 1) return s;

    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) max = arr[i];
    }

    for (int exp = 1; max / exp > 0; exp *= 10) {
        counting_sort_by_digit(arr, n, exp, &s);
    }
    return s;
}