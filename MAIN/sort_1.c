#include "sort_1.h"
#include <stdlib.h>

/* ПУЗЫЁК */
Sorts bubble_sort(int *a, int n) {
    Sorts s = {0, 0};
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            s.sravneniya++;
            if (a[j] > a[j + 1]) {
                int tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
                s.perestavka++;
            }
        }
    }
    return s;
}


/* ШЕЙКЕР */
Sorts shaker_sort(int *a, int n) {
    Sorts s = {0, 0};
    int left = 0;
    int right = n - 1;
    int swapped = 1;

    while (swapped) {
        swapped = 0;
        for (int i = left; i < right; i++) {
            s.sravneniya++;
            if (a[i] > a[i + 1]) {
                int tmp = a[i];
                a[i] = a[i + 1];
                a[i + 1] = tmp;
                s.perestavka++;
                swapped = 1;
            }
        }
        right--;
        for (int i = right; i > left; i--) {
            s.sravneniya++;
            if (a[i] < a[i - 1]) {
                int tmp = a[i];
                a[i] = a[i - 1];
                a[i - 1] = tmp;
                s.perestavka++;
                swapped = 1;
            }
        }
        left++;
    }
    return s;
}

/* ГНОМЬЯ */
Sorts gnome_sort(int *a, int n) {
    Sorts s = {0, 0};
    int index = 0;

    while (index < n) {
        if (index == 0) {
            index++;
        }
        s.sravneniya++;
        if (a[index] >= a[index - 1]) {
            index++;
        } else {
            int tmp = a[index];
            a[index] = a[index - 1];
            a[index - 1] = tmp;
            s.perestavka++;
            index--;
        }
    }
    return s;
}

/* СЛИЯНИЕ */
static void merge(int *a, int *tmp, int left, int mid, int right, Sorts *s) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        s->sravneniya++;
        if (a[i] <= a[j])
            tmp[k++] = a[i++];
        else
            tmp[k++] = a[j++];
        s->perestavka++;
    }
    while (i <= mid) {
        tmp[k++] = a[i++];
        s->perestavka++;
    }
    while (j <= right) {
        tmp[k++] = a[j++];
        s->perestavka++;
    }
    for (k = left; k <= right; k++) {
        a[k] = tmp[k];
        s->perestavka++;
    }
}

static void merge_rec(int *a, int *tmp, int left, int right, Sorts *s) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    merge_rec(a, tmp, left, mid, s);
    merge_rec(a, tmp, mid + 1, right, s);
    merge(a, tmp, left, mid, right, s);
}

Sorts merge_sort(int *a, int n) {
    Sorts s = {0, 0};
    if (n < 2) return s;

    int *tmp = malloc(n * sizeof(int));
    if (tmp == NULL) return s;

    merge_rec(a, tmp, 0, n - 1, &s);
    free(tmp);
    return s;
}