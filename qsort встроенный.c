#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_LEN 256

// Функция сравнения для встроенной qsort
int compare_strings(const void* a, const void* b) {
    return strcmp((const char*)a, (const char*)b);
}

int main() {
    FILE* in = fopen("/users/staff/staroverov/lectures/images/t0.txt", "r");
    if (!in) return 1;

    char (*words)[MAX_LEN] = malloc(MAX_WORDS * MAX_LEN);
    int count = 0;
    while (count < MAX_WORDS && fscanf(in, "%255s", words[count]) == 1) count++;
    fclose(in);

    // Встроенная быстрая сортировка
    qsort(words, count, MAX_LEN, compare_strings);

    FILE* out = fopen("./t0.txt", "w");
    if (out) {
        for (int i = 0; i < count; i++) fprintf(out, "%s\n", words[i]);
        fclose(out);
    }
    free(words);
    return 0;
}