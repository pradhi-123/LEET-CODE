
#include <stdlib.h>

int* maxSlidingWindow(int* nums, int numsSize, int k, int* returnSize) {
    *returnSize = 0;

    if (numsSize == 0 || k <= 0 || k > numsSize)
        return NULL;

    int *res = malloc((numsSize - k + 1) * sizeof(int));
    int *deque = malloc(numsSize * sizeof(int));

    int front = 0, rear = -1;

    for (int i = 0; i < numsSize; i++) {

        while (front <= rear && deque[front] <= i - k)
            front++;

        while (front <= rear && nums[deque[rear]] <= nums[i])
            rear--;

        deque[++rear] = i;

        if (i >= k - 1) {
            res[(*returnSize)++] = nums[deque[front]];
        }
    }

    free(deque);
    return res;
}
