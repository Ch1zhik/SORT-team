#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "common.h"
#include "data.h"
#include "report.h"
#include "sort_1.h"  //Названия сортировок каждому
#include "sort_2.h"    
#include "sort_3.h"     

static const Alg algs[] = {
    {"пузырек",       bubble_sort},
    {"выбор",         selection_sort},
    {"вставками",     insertion_sort},
    {"шейкер",        shaker_sort},
    {"гномья",        gnome_sort},
    {"расческой",     comb_sort},
    {"Шелла",         shell_sort},
    {"быстрая",       quick_sort},
    {"слиянием",      merge_sort},
    {"пирамидальная", heap_sort},
    {"подсчетом",     counting_sort},
    {"поразрядная",   radix_sort}
};
#define ALG_COUNT ((int)(sizeof(algs) / sizeof(algs[0])))

int main(void) {
    Mtype types[3] = {M_random, M_down, M_up};
    const char *names[3] = {
        "случайный массив",
        "массив по убыванию",
        "почти по возрастанию"
    };

    srand((unsigned)time(NULL));

    int *original = malloc(N * sizeof(int));
    int *loaded   = malloc(N * sizeof(int));
    if (original == NULL || loaded == NULL) {
        printf("Не хватило памяти\n");
        free(original);
        free(loaded);
        return 1;
    }

    remove(RESULT);                              

    for (int t = 0; t < 3; t++) { // Создаeм отчёт
        fill_array(original, N, types[t]);       

        if (save_array(DATA, original, N) != 0) {
            printf("Не удалось записать %s\n", DATA);
            break;
        }
        if (load_array(DATA, loaded, N) != 0) {  
            printf("Не удалось прочитать %s\n", DATA);
            break;
        }

        run_benchmark(names[t], algs, ALG_COUNT, loaded, N, RESULT);  // таблица
    }

    free(original);
    free(loaded);
    return 0;
}