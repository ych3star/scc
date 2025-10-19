#include <stdio.h>

// 分区函数
int partition(int arr[], int left, int right) {
    int pivot = arr[left];
    int i = left, j = right;
    while (i < j) {
        while (i < j && arr[j] >= pivot) j--;
        while (i < j && arr[i] <= pivot) i++;
        if (i < j) {
            int tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
        }
    }
    arr[left] = arr[i];
    arr[i] = pivot;
    return i;
}

// 递归版快速排序
void quicksort_recursive(int arr[], int left, int right) {
    if (left >= right) return;
    int pivotidx = partition(arr, left, right);
    quicksort_recursive(arr, left, pivotidx - 1);
    quicksort_recursive(arr, pivotidx + 1, right);
}

// 非递归版快速排序
void quicksort_nonrecursive(int arr[], int length) {
    if (length <= 1) return;
    int stack[100];
    int top = -1;
    stack[++top] = 0;
    stack[++top] = length - 1;
    while (top != -1) {
        int right = stack[top--];
        int left = stack[top--];
        int pivotidx = partition(arr, left, right);
        if (left < pivotidx - 1) {
            stack[++top] = left;
            stack[++top] = pivotidx - 1;
        }
        if (pivotidx + 1 < right) {
            stack[++top] = pivotidx + 1;
            stack[++top] = right;
        }
    }
}

int main() {
    int n;
    scanf("%d", &n);
    int arr[n];
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);
    // 递归版
    quicksort_recursive(arr, 0, n - 1);
    printf("递归版结果：\n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
    // 非递归版
    // 重新输入数据
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);
    quicksort_nonrecursive(arr, n);
    printf("非递归版结果：\n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
    return 0;
}
//考虑pivot选择 也即基准数的选择的影响
//优化策略一 三数取中 选择数组开头，中间，结尾的元素。通过比较选取中间的元素作为快速排序的基准值

int median_of_three(int arr[], int left, int right) {
    int mid = left + (right - left) / 2;
    if ((arr[left] <= arr[mid] && arr[mid] <= arr[right]) || (arr[right] <= arr[mid] && arr[mid] <= arr[left]))
        return mid;
    else if ((arr[mid] <= arr[left] && arr[left] <= arr[right]) || (arr[right] <= arr[left] && arr[left] <= arr[mid]))
        return left;
    else
        return right;
}
// 利用线性同余法生成范围内的随机数，实现随机基准数
// 线性同余随机数生成（更新种子，返回[left, right]范围值）
int lcg_rand(int *seed, int left, int right) {
    // 标准LCG参数（16807是乘子，2147483647是模数，保证随机性和周期）
    *seed = (16807 * *seed) % 2147483647;
    // 映射随机数到[left, right]区间（通过取模+偏移实现）
    return left + (*seed % (right - left + 1));
}