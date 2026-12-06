
int* maxSlidingWindow(int* nums, int numsSize, int k, int* returnSize) {
    int *ans = malloc((numsSize-k+1) * sizeof(int));
    int *dq = malloc(numsSize * sizeof(int));

    int front = 0, rear = 0;
    *returnSize = 0;

    for (int i = 0; i < numsSize; i++) {

        while (front < rear && dq[front] <= i-k)
            front++;

        while (front < rear && nums[dq[rear-1]] <= nums[i])
            rear--;

        dq[rear++] = i;

        if (i >= k-1)
            ans[(*returnSize)++] = nums[dq[front]];
    }

    free(dq);
    return ans;
}
