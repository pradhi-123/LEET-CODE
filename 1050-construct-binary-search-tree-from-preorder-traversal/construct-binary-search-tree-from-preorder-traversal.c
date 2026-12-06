
struct TreeNode* build(int* preorder, int size, int* index, int min, int max) {
    if (*index >= size)
        return NULL;

    int val = preorder[*index];

    if (val <= min || val >= max)
        return NULL;

    struct TreeNode* root = malloc(sizeof(struct TreeNode));
    root->val = val;
    root->left = NULL;
    root->right = NULL;

    (*index)++;

    root->left = build(preorder, size, index, min, val);
    root->right = build(preorder, size, index, val, max);

    return root;
}

struct TreeNode* bstFromPreorder(int* preorder, int preorderSize) {
    int index = 0;
    return build(preorder, preorderSize, &index, INT_MIN, INT_MAX);
}
