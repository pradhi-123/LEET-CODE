
int* largestValues(struct TreeNode* root, int* returnSize) {
    int *res = malloc(10000 * sizeof(int));
    *returnSize = 0;

    if (root == NULL)
        return res;

    struct TreeNode* q[10000];
    int front = 0, rear = 0;

    q[rear++] = root;

    while (front < rear) {
        int size = rear - front;
        int max = INT_MIN;

        for (int i = 0; i < size; i++) {
            struct TreeNode* temp = q[front++];

            if (temp->val > max)
                max = temp->val;

            if (temp->left)
                q[rear++] = temp->left;

            if (temp->right)
                q[rear++] = temp->right;
        }

        res[(*returnSize)++] = max;
    }

    return res;
}
