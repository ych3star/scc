#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <omp.h>

#define MAX_DATA 500000
#define DATA_FILE "test_data.txt"
#define RESULT_FILE "results.csv"
#define CPU_CORES 2

void swap(int *a, int *b) { int t=*a;*a=*b;*b=t; }

int median_pivot(int arr[], int left, int right) {
    int mid = left + (right - left)/2;
    if (arr[left] > arr[mid]) swap(&arr[left], &arr[mid]);
    if (arr[left] > arr[right]) swap(&arr[left], &arr[right]);
    if (arr[mid] > arr[right]) swap(&arr[mid], &arr[right]);
    swap(&arr[mid], &arr[right-1]);
    return arr[right-1];
}

int random_pivot(int arr[], int left, int right) {
    int p = left + rand() % (right - left + 1);
    swap(&arr[p], &arr[right]);
    return arr[right];
}

void qsort_recursive(int arr[], int left, int right, int use_median) {
    if (left < right) {
        int pivot, i, j;
        if (use_median && right-left+1 >= 3) pivot = median_pivot(arr, left, right);
        else pivot = random_pivot(arr, left, right);
        
        i = left - 1;
        for (j = left; j < right; j++) {
            if (arr[j] <= pivot) {
                i++;
                swap(&arr[i], &arr[j]);
            }
        }
        swap(&arr[i+1], &arr[right]);
        int pi = i + 1;
        
        qsort_recursive(arr, left, pi-1, use_median);
        qsort_recursive(arr, pi+1, right, use_median);
    }
}

void qsort_non_recursive(int arr[], int left, int right, int use_median) {
    int stack[right - left + 1];
    int top = -1;
    stack[++top] = left;
    stack[++top] = right;
    
    while (top >= 0) {
        right = stack[top--];
        left = stack[top--];
        
        if (left < right) {
            int pivot, i, j;
            if (use_median && right-left+1 >=3) pivot = median_pivot(arr, left, right);
            else pivot = random_pivot(arr, left, right);
            
            i = left - 1;
            for (j = left; j < right; j++) {
                if (arr[j] <= pivot) {
                    i++;
                    swap(&arr[i], &arr[j]);
                }
            }
            swap(&arr[i+1], &arr[right]);
            int pi = i + 1;
            
            stack[++top] = left;
            stack[++top] = pi - 1;
            stack[++top] = pi + 1;
            stack[++top] = right;
        }
    }
}

void merge(int arr[], int left, int mid, int right, int temp[]) {
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) temp[k++] = arr[i++];
        else temp[k++] = arr[j++];
    }
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
    for (i = left; i <= right; i++) arr[i] = temp[i];
}

void merge_serial(int arr[], int left, int right, int temp[]) {
    if (left < right) {
        int mid = left + (right - left)/2;
        merge_serial(arr, left, mid, temp);
        merge_serial(arr, mid+1, right, temp);
        merge(arr, left, mid, right, temp);
    }
}

void merge_parallel(int arr[], int left, int right, int temp[], int depth) {
    if (left < right) {
        if (depth <= 0) {
            merge_serial(arr, left, right, temp);
            return;
        }
        int mid = left + (right - left)/2;
        #pragma omp parallel sections num_threads(2)
        {
            #pragma omp section
            merge_parallel(arr, left, mid, temp, depth-1);
            #pragma omp section
            merge_parallel(arr, mid+1, right, temp, depth-1);
        }
        merge(arr, left, mid, right, temp);
    }
}

void generate_data(const char *fname, int size) {
    FILE *f = fopen(fname, "w");
    if (!f) { perror("fopen"); exit(1); }
    int i;
    for (i = 0; i < size; i++) {
        fprintf(f, "%d\n", rand() % (2*size) - size);
    }
    fclose(f);
}

int read_data(const char *fname, int arr[], int max) {
    FILE *f = fopen(fname, "r");
    if (!f) { perror("fopen"); exit(1); }
    int count = 0, num;
    while (count < max && fscanf(f, "%d", &num) == 1) {
        arr[count++] = num;
    }
    fclose(f);
    return count;
}

int is_sorted(int arr[], int size) {
    int i;
    for (i = 0; i < size-1; i++) {
        if (arr[i] > arr[i+1]) return 0;
    }
    return 1;
}

double get_time() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1e6;
}

long get_memory() {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    return usage.ru_maxrss;
}

void test_sort(const char *name, void (*sort)(int*,int,int,int), 
              int arr[], int size, int param, FILE *f, const char *opt) {
    int *copy = malloc(size * sizeof(int));
    int i;
    for (i = 0; i < size; i++) copy[i] = arr[i];
    
    long mem_before = get_memory();
    double start = get_time();
    sort(copy, 0, size-1, param);
    double end = get_time();
    long mem_after = get_memory();
    
    int sorted = is_sorted(copy, size);
    fprintf(f, "%s,%s,%d,%d,%.6f,%ld\n", name, opt, size, sorted, end-start, mem_after-mem_before);
    printf("%s %s %d: %.6fs, %ldKB, %s\n", name, opt, size, end-start, (mem_after-mem_before)/1024, sorted ? "OK" : "FAIL");
    
    free(copy);
}

void test_merge_parallel(int arr[], int size, FILE *f, const char *opt) {
    int *copy = malloc(size * sizeof(int));
    int *temp = malloc(size * sizeof(int));
    int i;
    for (i = 0; i < size; i++) copy[i] = arr[i];
    
    long mem_before = get_memory();
    double start = get_time();
    merge_parallel(copy, 0, size-1, temp, CPU_CORES);
    double end = get_time();
    long mem_after = get_memory();
    
    int sorted = is_sorted(copy, size);
    fprintf(f, "merge_parallel,%s,%d,%d,%.6f,%ld\n", opt, size, sorted, end-start, mem_after-mem_before);
    printf("merge_parallel %s %d: %.6fs, %ldKB, %s\n", opt, size, end-start, (mem_after-mem_before)/1024, sorted ? "OK" : "FAIL");
    
    free(copy);
    free(temp);
}

int main() {
    srand(time(NULL));
    const int sizes[] = {100000, 200000, 300000, 400000, 500000};
    const int num_sizes = 5;
    const char *opt = getenv("OPT_LEVEL");
    if (!opt) opt = "O0";
    
    FILE *f = fopen(RESULT_FILE, "a");
    if (!f) { perror("fopen"); exit(1); }
    
    omp_set_num_threads(CPU_CORES);
    
    int i;
    for (i = 0; i < num_sizes; i++) {
        int size = sizes[i];
        generate_data(DATA_FILE, size);
        
        int *data = malloc(size * sizeof(int));
        int actual = read_data(DATA_FILE, data, size);
        if (actual != size) { fprintf(stderr, "Size mismatch\n"); exit(1); }
        
        test_sort("qsort_rec_median", qsort_recursive, data, size, 1, f, opt);
        test_sort("qsort_rec_random", qsort_recursive, data, size, 0, f, opt);
        test_sort("qsort_nonrec_median", qsort_non_recursive, data, size, 1, f, opt);
        test_sort("qsort_nonrec_random", qsort_non_recursive, data, size, 0, f, opt);
        test_merge_parallel(data, size, f, opt);
        
        free(data);
    }
    
    fclose(f);
    return 0;
}