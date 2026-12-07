
#include <stdlib.h>

struct Info {
    int val;
    int row;
    int col;
};

struct Item {
    struct TreeNode* node;
    int row;
    int col;
};

int compare(const void* a, const void* b) {
    struct Info* x = (struct Info*)a;
    struct Info* y = (struct Info*)b;

    if (x->col != y->col)
        return x->col - y->col;

    if (x->row != y->row)
        return x->row - y->row;

    return x->val - y->val;
}

int** verticalTraversal(struct TreeNode* root, int* returnSize, int** returnColumnSizes) {
    struct Info arr[1000];
    struct Item q[1000];

    int count = 0;
    int front = 0, rear = 0;

    *returnSize = 0;
    *returnColumnSizes = malloc(1000 * sizeof(int));

    if (root == NULL)
        return NULL;

    q[rear++] = (struct Item){root, 0, 0};

    while (front < rear) {
        struct Item temp = q[front++];

        arr[count++] = (struct Info){
            temp.node->val, temp.row, temp.col
        };

        if (temp.node->left) {
            q[rear++] = (struct Item){
                temp.node->left, temp.row + 1, temp.col - 1
            };
        }

        if (temp.node->right) {
            q[rear++] = (struct Item){
                temp.node->right, temp.row + 1, temp.col + 1
            };
        }
    }

    qsort(arr, count, sizeof(struct Info), compare);

    int** result = malloc(count * sizeof(int*));

    int i = 0;

    while (i < count) {
        int j = i;

        while (j < count && arr[j].col == arr[i].col)
            j++;

        int size = j - i;

        result[*returnSize] = malloc(size * sizeof(int));

        for (int k = 0; k < size; k++)
            result[*returnSize][k] = arr[i + k].val;

        (*returnColumnSizes)[*returnSize] = size;
        (*returnSize)++;

        i = j;
    }

    return result;
}
