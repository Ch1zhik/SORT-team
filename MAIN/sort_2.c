#include "sort_2.h"

static void swap(int *x, int *y, Sorts *s) {
    int tmp = *x;
    *x = *y;
    *y = tmp;
    s->perestavka++;
}

/* РАСЧЁСКА */
Sorts comb_sort(int *a, int n) {
    Sorts s = {0, 0};
    int gap = n;
    int swapped = 1;

    while (gap > 1 || swapped) {
        gap = gap * 10 / 13;
        if (gap < 1) gap = 1;

        swapped = 0;
        for (int i = 0; i + gap < n; i++) {
            s.sravneniya++;
            if (a[i] > a[i + gap]) {
                swap(&a[i], &a[i + gap], &s);
                swapped = 1;
            }
        }
    }
    return s;
}

/* ШЕЛЛА */
Sorts shell_sort(int *a, int n) {
    Sorts s = {0, 0};

    for (int gap = n / 2; gap > 0; gap = gap / 2) {
        for (int i = gap; i < n; i++) {
            int j = i;
            while (j >= gap) {
                s.sravneniya++;
                if (a[j - gap] > a[j]) {
                    swap(&a[j - gap], &a[j], &s);
                    j = j - gap;
                } else {
                    break;
                }
            }
        }
    }
    return s;
}

/* БЫСТРАЯ */
static void quick_rec(int *a, int left, int right, Sorts *s) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    if (mid != right) swap(&a[mid], &a[right], s);
    int pivot = a[right];

    int p = left;
    for (int i = left; i < right; i++) {
        s->sravneniya++;
        if (a[i] < pivot) {
            if (i != p) swap(&a[i], &a[p], s);
            p++;
        }
    }
    if (p != right) swap(&a[p], &a[right], s);

    quick_rec(a, left, p - 1, s);
    quick_rec(a, p + 1, right, s);
}

Sorts quick_sort(int *a, int n) {
    Sorts s = {0, 0};
    quick_rec(a, 0, n - 1, &s);
    return s;
}

/* ПИРАМИДАЛЬНАЯ */
static void sift_down(int *a, int root, int end, Sorts *s) {
    while (2 * root + 1 <= end) {
        int child = 2 * root + 1;

        if (child + 1 <= end) {
            s->sravneniya++;
            if (a[child + 1] > a[child]) child = child + 1;
        }

        s->sravneniya++;
        if (a[root] < a[child]) {
            swap(&a[root], &a[child], s);
            root = child;
        } else {
            break;
        }
    }
}

Sorts heap_sort(int *a, int n) {
    Sorts s = {0, 0};

    for (int i = n / 2 - 1; i >= 0; i--)
        sift_down(a, i, n - 1, &s);

    for (int end = n - 1; end > 0; end--) {
        swap(&a[0], &a[end], &s);
        sift_down(a, 0, end - 1, &s);
    }
    return s;
}