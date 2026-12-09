#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "report.h"
#include "data.h"

#define REPEATS  100
#define BAR_MAX  20
#define BAR      "█"
#define BAR_LOW  "░"

static int is_sorted(const int *a, int n) {
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i])
            return 0;
    return 1;
}

static int bukvi(const char *s) {
    int len = 0;
    for (; *s; s++)
        if (((unsigned char)*s & 0xC0) != 0x80)
            len++;
    return len;
}

static void spaces(FILE *out, int k) {
    for (; k > 0; k--)
        fputc(' ', out);
}

static void left(FILE *out, const char *s, int width) {
    fputs(s, out);
    spaces(out, width - bukvi(s));
}

static void right(FILE *out, const char *s, int width) {
    spaces(out, width - bukvi(s));
    fputs(s, out);
}

static void put_bar(FILE *out, long value, long max) {
    if (value == 0) {
        fputs(BAR_LOW, out);
        return;
    }
    int len = (int)(value * BAR_MAX / max);
    if (len < 1)
        len = 1;
    for (int i = 0; i < len; i++)
        fputs(BAR, out);
}

static void print_table(FILE *out, const char *title, const Alg *algs, int count,
                        const Sorts *st, const double *ms, int n) {
    long max = 0;
    for (int i = 0; i < count; i++)
        if (st[i].sravneniya > max)
            max = st[i].sravneniya;

    fprintf(out, "N=%d  (%s)\n", n, title);
    left(out, "алгоритм", 16);
    right(out, "сравнений", 12);
    right(out, "перестановок", 14);
    right(out, "время", 10);
    fputc('\n', out);

    for (int i = 0; i < count; i++) {
        left(out, algs[i].name, 16);
        fprintf(out, "%12ld%14ld%7.2f мс  ", st[i].sravneniya, st[i].perestavka, ms[i]);
        put_bar(out, st[i].sravneniya, max);
        fputc('\n', out);
    }
    fputc('\n', out);
}

void run(const char *title, const Alg *algs, int count,
                   const int *data, int n, const char *file) {
    int    *work = malloc(n * sizeof(int));
    Sorts  *st   = malloc(count * sizeof(Sorts));
    double *ms   = malloc(count * sizeof(double));

    if (work == NULL || st == NULL || ms == NULL) {
        printf("Не хватило памяти\n");
        free(work);
        free(st);
        free(ms);
        return;
    }

    for (int i = 0; i < count; i++) {
        clock_t t0 = clock();
        for (int r = 0; r < REPEATS; r++) {
            copy(data, work, n);          // каждый раз свежая копия
            st[i] = algs[i].func(work, n);
        }
        clock_t t1 = clock();
        ms[i] = (t1 - t0) * 1000.0 / CLOCKS_PER_SEC / REPEATS;

        if (!is_sorted(work, n))
            printf("ВНИМАНИЕ: сортировка \"%s\" работает неправильно!\n", algs[i].name);
    }

    print_table(stdout, title, algs, count, st, ms, n);

    FILE *f = fopen(file, "a");
    if (f != NULL) {
        print_table(f, title, algs, count, st, ms, n);
        fclose(f);
    } else {
        printf("Не удалось открыть %s\n", file);
    }

    free(work);
    free(st);
    free(ms);
}