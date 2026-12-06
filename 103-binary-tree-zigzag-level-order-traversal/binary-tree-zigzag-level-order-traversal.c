
int** zigzagLevelOrder(struct TreeNode* root, int* returnSize, int** returnColumnSizes) {
    int **res = malloc(1000 * sizeof(int*));
    *returnColumnSizes = malloc(1000 * sizeof(int));
    *returnSize = 0;

    if (root == NULL)
        return res;

    struct TreeNode* q[10000];
    int front = 0, rear = 0;
    int leftToRight = 1;

    q[rear++] = root;

    while (front < rear) {
        int size = rear - front;
        int *level = malloc(size * sizeof(int));

        for (int i = 0; i < size; i++) {
            struct TreeNode* temp = q[front++];

            int index = leftToRight ? i : size - 1 - i;
            level[index] = temp->val;

            if (temp->left)
                q[rear++] = temp->left;

            if (temp->right)
                q[rear++] = temp->right;
        }

        res[*returnSize] = level;
        (*returnColumnSizes)[*returnSize] = size;
        (*returnSize)++;

        leftToRight = !leftToRight;
    }

    return res;
}
