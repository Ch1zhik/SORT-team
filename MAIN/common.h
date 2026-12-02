#ifndef COMMON_H
#define COMMON_H
#define N
#define DATA
#define RESULT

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