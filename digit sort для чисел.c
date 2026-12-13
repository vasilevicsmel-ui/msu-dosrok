#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_LEN 11 // 10 цифр + завершающий '\0'

// Возвращает код символа для сортировки. 
// 0 означает отсутствие символа (строка короче индекса), что лексикографически меньше любой цифры.
// 1-10 соответствуют символам '0'-'9'.
int get_char_code(const char* str, int index) {
    int len = strlen(str);
    if (index >= len) return 0;
    return str[index] - '0' + 1;
}

void counting_sort_for_radix(char arr[][MAX_LEN], int n, int exp_index) {
    char (*output)[MAX_LEN] = malloc(n * MAX_LEN);
    int count[12] = { 0 }; // Диапазон кодов: 0 до 11

    for (int i = 0; i < n; i++) {
        int code = get_char_code(arr[i], exp_index);
        count[code]++;
    }

    for (int i = 1; i < 12; i++) {
        count[i] += count[i - 1];
    }

    // Обратный проход для устойчивости сортировки
    for (int i = n - 1; i >= 0; i--) {
        int code = get_char_code(arr[i], exp_index);
        strcpy(output[count[code] - 1], arr[i]);
        count[code]--;
    }

    for (int i = 0; i < n; i++) {
        strcpy(arr[i], output[i]);
    }
    free(output);
}

void radix_sort(char arr[][MAX_LEN], int n, int max_len) {
    // Сортируем от младшего разряда к старшему (LSD Radix Sort)
    for (int i = max_len - 1; i >= 0; i--) {
        counting_sort_for_radix(arr, n, i);
    }
}

int main() {
    FILE* in = fopen("/users/staff/staroverov/lectures/images/t1.txt", "r");
    if (!in) return 1;

    char (*words)[MAX_LEN] = malloc(MAX_WORDS * MAX_LEN);
    int count = 0;
    int max_len = 0;

    while (count < MAX_WORDS && fscanf(in, "%10s", words[count]) == 1) {
        int len = strlen(words[count]);
        if (len > max_len) max_len = len;
        count++;
    }
    fclose(in);

    if (max_len == 0) max_len = 1; // Защита от пустого файла

    radix_sort(words, count, max_len);

    FILE* out = fopen("./t1.txt", "w");
    if (out) {
        for (int i = 0; i < count; i++) fprintf(out, "%s\n", words[i]);
        fclose(out);
    }
    free(words);
    return 0;
}