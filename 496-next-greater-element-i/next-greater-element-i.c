int* nextGreaterElement(int* nums1, int nums1Size, int* nums2, int nums2Size, int* returnSize) {
    int *res = (int*)malloc(nums1Size * sizeof(int));
    int stack[nums2Size], top = -1;

    int nge[10001];

    for (int i = nums2Size - 1; i >= 0; i--) {
        while (top != -1 && stack[top] <= nums2[i])
            top--;

        if (top == -1)
            nge[nums2[i]] = -1;
        else
            nge[nums2[i]] = stack[top];

        stack[++top] = nums2[i];
    }

    for (int i = 0; i < nums1Size; i++)
        res[i] = nge[nums1[i]];

    *returnSize = nums1Size;
    return res;
}