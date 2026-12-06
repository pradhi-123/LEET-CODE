
struct TreeNode* build(struct TreeNode* root, int val) {
    if (root == NULL) {
        struct TreeNode* node = malloc(sizeof(struct TreeNode));
        node->val = val;
        node->left = NULL;
        node->right = NULL;
        return node;
    }

    if (val < root->val)
        root->left = build(root->left, val);
    else
        root->right = build(root->right, val);

    return root;
}

struct TreeNode* bstFromPreorder(int* preorder, int preorderSize) {
    struct TreeNode* root = NULL;

    for (int i = 0; i < preorderSize; i++)
        root = build(root, preorder[i]);

    return root;
}
