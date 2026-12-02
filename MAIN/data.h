#ifndef DATA_H
#define DATA_H
#include "common.h"

void fill_array(int *a, int n, Mtype t);
void copy(const int *src, int *dst, int n);
int  save_M(const char *file, const int *a, int n);  
int  load_M(const char *file, int *a, int n);        
#endif