
#include <stdlib.h>

#define B 1000

void heapify(int a[], int n, int i, int base)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if(left < n && a[base + left] > a[base + largest])
        largest = left;

    if(right < n && a[base + right] > a[base + largest])
        largest = right;

    if(largest != i)
    {
        int temp = a[base + i];
        a[base + i] = a[base + largest];
        a[base + largest] = temp;

        heapify(a, n, largest, base);
    }
}

void heapSort(int a[], int n, int base)
{
    for(int i = n / 2 - 1; i >= 0; i--)
        heapify(a, n, i, base);

    for(int i = n - 1; i > 0; i--)
    {
        int temp = a[base];
        a[base] = a[base + i];
        a[base + i] = temp;

        heapify(a, i, 0, base);
    }
}

int* sortArray(int* nums, int numsSize, int* returnSize)
{
    *returnSize = numsSize;

    int count[B] = {0};
    int start[B] = {0};
    int next[B] = {0};

    int *temp = malloc(numsSize * sizeof(int));

    for(int i = 0; i < numsSize; i++)
    {
        int idx = (nums[i] + 50000) / 101;
        count[idx]++;
    }

    for(int i = 1; i < B; i++)
        start[i] = start[i - 1] + count[i - 1];

    for(int i = 0; i < B; i++)
        next[i] = start[i];

    for(int i = 0; i < numsSize; i++)
    {
        int idx = (nums[i] + 50000) / 101;
        temp[next[idx]++] = nums[i];
    }

    for(int i = 0; i < B; i++)
        heapSort(temp, count[i], start[i]);

    for(int i = 0; i < numsSize; i++)
        nums[i] = temp[i];

    free(temp);
    return nums;
}
