#include <stdio.h>
int lower_bound(int arr[], int size, int value);
int upper_bound(int arr[], int size, int value);
int lower_bound(int arr[], int size, int value) {
	int left = 0;
	int right = size;
	while (left < right) {
		int mid = left + (right - left) / 2;
		if (arr[mid] < value) {
			left = mid + 1;

		}
		else {
			right = mid;
		}
	}
	return left;
}
int upper_bound(int arr[], int size, int value) {
	int left = 0;
	int right = size;
	while (left < right) {
		int mid = left + (right - left) / 2;
		if (arr[mid] <= value) {
			left = mid + 1;

		}
		else {
			right = mid;
		}
	}
	return left;
}
int main(void) {
	int arr[] = { 1,2,4,4,4,6,8,10 };
	int size = sizeof(arr) / sizeof(int);
	int value = 4;

	int lb = lower_bound(arr, size, value);
	int ub = upper_bound(arr, size, value);

	printf("Массив: ");
	for (int i = 0; i < size; i++) {
		printf("%d ", arr[i]);
	}
	printf("\n\n");

	printf("Значение: %d\n", value);
	printf("lower_bound: индекс %d (значение %d)\n", lb, (lb < size) ? arr[lb] : -1);
	printf("upper_bound: индекс %d (значение %d)\n", ub, (ub < size) ? arr[ub] : -1);
	printf("Количество элементов == %d: %d\n", value, ub - lb);
	return 0;
}