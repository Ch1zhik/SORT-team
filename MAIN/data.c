#include <stdio.h>
#include <stdlib.h>
#include "data.h"

void fill_array(int *a, int n, Mtype t) {
    for (int i = 0; i < n; i++) {
        if (t == M_random)
            a[i] = rand() % 10000;
        else if (t == M_down)
            a[i] = n - i;
        else
            a[i] = i;
    }
    if (t == M_up) {       //Перемешиваем
        for (int k = 0; k < 20; k++) {
            int i = rand() % n;
            int j = rand() % n;
            int tmp = a[i];
            a[i] = a[j];
            a[j] = tmp;
        }
    }
}
void copy(const int *src, int *dst, int n) {
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
}

int save_M(const char *file, const int *a, int n) { //сохраняем в файл
    FILE *f = fopen(file, "w");
    if (f == NULL)
        return 1;
    for (int i = 0; i < n; i++)
        fprintf(f, "%d\n", a[i]);
    fclose(f);
    return 0;
}

int load_M(const char *file, int *a, int n) { 
    FILE *f = fopen(file, "r");
    if (f == NULL)
        return 1;
    for (int i = 0; i < n; i++) {
        if (fscanf(f, "%d", &a[i]) != 1) {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}