#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

void merge(int arr[], int left, int mid, int right, int temp[]) {
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        temp[k++] = arr[i] <= arr[j] ? arr[i++] : arr[j++];
    }
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
    for (i = left; i <= right; i++) arr[i] = temp[i];
}
    //串行
void merge_serial(int arr[], int left, int right, int temp[]) {

    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_serial(arr, left, mid, temp);
        merge_serial(arr, mid + 1, right, temp);
        merge(arr, left, mid, right, temp);
    }
}
    //并行
void merge_parallel(int arr[], int left, int right, int temp[], int depth) {
    if (left < right) {
        if (depth <= 0) {
            merge_serial(arr, left, right, temp);
            return;
        }
        int mid = left + (right - left) / 2;
        #pragma omp parallel sections
        {
            #pragma omp section
            merge_parallel(arr, left, mid, temp, depth - 1);
            #pragma omp section
            merge_parallel(arr, mid + 1, right, temp, depth - 1);
        }
        merge(arr, left, mid, right, temp);
    }
}

int main() {
    int n, i;
    
    printf("Enter number of elements: ");
    scanf("%d", &n);
    if (n <= 0) {
        printf("Number of elements must be positive!\n");
        return 1;
    }
    
    int *arr = (int*)malloc(n * sizeof(int));
    int *temp = (int*)malloc(n * sizeof(int));
    printf("Enter %d integers (separated by spaces): ", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    
    omp_set_num_threads(2);
    printf("Threads used: %d\n", omp_get_max_threads());
    
    printf("Starting parallel sort...\n");
    merge_parallel(arr, 0, n - 1, temp, 1);
    
    printf("Sorted result: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    
    free(arr);
    free(temp);
    return 0;
}