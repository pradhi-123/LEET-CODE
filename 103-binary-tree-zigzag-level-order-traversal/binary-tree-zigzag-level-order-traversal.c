
int** zigzagLevelOrder(struct TreeNode* root, int* returnSize, int** returnColumnSizes) {
    int **ans = malloc(1000 * sizeof(int*));
    *returnColumnSizes = malloc(1000 * sizeof(int));

    *returnSize = 0;

    if (root == NULL)
        return ans;

    struct TreeNode* q[10000];
    int front = 0, rear = 0;
    int level = 0;

    q[rear++] = root;

    while (front < rear) {
        int size = rear - front;

        ans[level] = malloc(size * sizeof(int));
        (*returnColumnSizes)[level] = size;

        for (int i = 0; i < size; i++) {
            struct TreeNode* temp = q[front++];

            int index = (level % 2 == 0) ? i : size - 1 - i;
            ans[level][index] = temp->val;

            if (temp->left)
                q[rear++] = temp->left;

            if (temp->right)
                q[rear++] = temp->right;
        }

        level++;
    }

    *returnSize = level;
    return ans;
}
