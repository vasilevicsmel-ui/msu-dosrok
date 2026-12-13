#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_LEN 256

void swap_str(char* a, char* b) {
    char temp[MAX_LEN];
    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}

void quicksort_iterative(char arr[][MAX_LEN], int low, int high) {
    // Максимальный размер стека для худшего случая
    int* stack = (int*)malloc((high - low + 1) * 2 * sizeof(int));
    int top = -1;

    stack[++top] = low;
    stack[++top] = high;

    while (top >= 0) {
        high = stack[top--];
        low = stack[top--];

        if (low >= high) continue;

        int mid = low + (high - low) / 2;
        swap_str(arr[low], arr[mid]);

        char pivot[MAX_LEN];
        strcpy(pivot, arr[low]);

        int i = low + 1;
        int j = high;

        while (1) {
            while (i <= high && strcmp(arr[i], pivot) < 0) i++;
            while (j >= low + 1 && strcmp(arr[j], pivot) > 0) j--;
            if (i >= j) break;
            swap_str(arr[i], arr[j]);
            i++;
            j--;
        }
        swap_str(arr[low], arr[j]);

        // Заталкиваем в стек меньшие подмассивы для оптимизации памяти стека
        if (j - 1 > low) {
            stack[++top] = low;
            stack[++top] = j - 1;
        }
        if (high > j + 1) {
            stack[++top] = j + 1;
            stack[++top] = high;
        }
    }
    free(stack);
}

int main() {
    FILE* in = fopen("/users/staff/staroverov/lectures/images/t0.txt", "r");
    if (!in) { perror("Ошибка открытия входного файла"); return 1; }

    char (*words)[MAX_LEN] = malloc(MAX_WORDS * MAX_LEN);
    int count = 0;
    while (count < MAX_WORDS && fscanf(in, "%255s", words[count]) == 1) {
        count++;
    }
    fclose(in);

    quicksort_iterative(words, 0, count - 1);

    FILE* out = fopen("./t0.txt", "w");
    if (out) {
        for (int i = 0; i < count; i++) fprintf(out, "%s\n", words[i]);
        fclose(out);
    }
    free(words);
    return 0;
}