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
    {"пузыёк",       bubble_sort},
    {"выборка",         selection_sort},
    {"вставки",     insertion_sort},
    {"шейкер",        shaker_sort},
    {"гном",        gnome_sort},
    {"расческа",     comb_sort},
    {"Шелла",         shell_sort},
    {"быстрая",       quick_sort},
    {"слияние",      merge_sort},
    {"пирамидальная", heap_sort},
    {"подсчётом",     counting_sort},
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

    int *origa = malloc(N * sizeof(int));
    int *loaded   = malloc(N * sizeof(int));
    if (origa == NULL || loaded == NULL) {
        printf("Не хватило памяти\n");
        free(origa);
        free(loaded);
        return 1;
    }

    remove(RESULT);                              

    for (int t = 0; t < 3; t++) { // Создаeм отчёт
        fill_array(origa, N, types[t]);       

        if (save_M(DATA, origa, N) != 0) {
            printf("Не удалось записать %s\n", DATA);
            break;
        }
        if (load_M(DATA, loaded, N) != 0) {  
            printf("Не удалось прочитать %s\n", DATA);
            break;
        }

        run(names[t], algs, ALG_COUNT, loaded, N, RESULT);  // таблица
    }

    free(origa);
    free(loaded);
    return 0;
}