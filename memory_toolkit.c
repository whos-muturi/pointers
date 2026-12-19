#include <stdio.h>
#include <stddef.h>

int swap(int *a, int *b) {
  if (a == NULL || b == NULL) {
	  return -1;
  }
  int temp = *a;
  *a = *b;
  *b = temp;
  return 0;
}

int find_max_min(int *arr, size_t n, int *max_out, int *min_out) {
  if (arr == NULL || n == 0 || min_out == NULL || max_out == NULL) {
	  return -1;
  }

  const int *p = arr;
  const int *end = arr + n;
  int min = *p;
  int max = *p;

  for (p = arr + 1; p < end; p++) {
    if (*p < min)
		min = *p;
    if (*p > max) max = *p;
  }
  *max_out = max;
  *min_out = min;
  return 0;

}
int sumAndAvg(int *arr, size_t n, int *sumOut, float *avgOut) {
  if (arr == NULL || n == 0 || sumOut == NULL || avgOut == NULL) {

      return -1;
  }
  long long sum = 0;
  for (const int *p = arr; p < arr + n; p++) {

      sum += *p;
  }
  *sumOut = sum;
  *avgOut = (double)sum / (double)n;
  return 0;
}

int reverse_arr(int *arr, size_t n) {
  int *left = arr;
  int *right = arr + n - 1;

  while (left < right) {
    int temp = *left;
    *left++ = *right;
    *right-- = temp;
  }
  return 0;
}

int fill_array(int *arr, size_t n, int value) {
  if (arr == NULL) {

      return -1;
  }
  for (int *p = arr; p < arr + n; p++) {
	  *p = value;
  }
  return 0;
}

int main() {
	int first = 4, second = 8;
    printf("Before swap: first=%d, second=%d\n", first, second);
    swap(&first, &second);
    printf("After swap: first=%d, second=%d\n\n", first, second);

    int numbers[] = {3, 5, 8, 2, 4};
    size_t n = sizeof numbers / sizeof numbers[0];

    int min, max;
    if (find_max_min(numbers, n, &max, &min) == 0) {
		printf("Min: %d, Max: %d\n", min, max);
    }
    long long sum;
    double avg;
    if (sumAndAvg(numbers, n, &sum, &avg) == 0) {
		printf("Sum: %lld, average:%.2f\n", sum, avg);
    }

    int rev = reverse_arr(numbers, n);
    printf("reversed: %d", rev);

    fill_array(numbers, n, 9);


    if (find_max_min(NULL, n, &max, &min) != 0) {

		printf("\nfind_min_max(Null,...) reported invalid input\n");
    }

    
    
  return 0;
}
