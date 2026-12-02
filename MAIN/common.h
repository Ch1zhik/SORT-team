#ifndef COMMON_H
#define COMMON_H
#define N 1000
#define DATA "data.txt"
#define RESULT "report.txt"

typedef struct{
    long sravneniya;
    long perestavka;
} Sorts;

typedef Sorts (*Sort_f)(int *a, int n);

typedef struct{
    const char *name;
    Sort_f func;
} Alg;

typedef enum{
    M_random,
    M_down,
    M_up
} Mtype;

#endif