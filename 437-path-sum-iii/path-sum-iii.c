
int countFrom(struct TreeNode* root, long long target) {
    if (root == NULL)
        return 0;

    int count = (root->val == target);

    count += countFrom(root->left, target - root->val);
    count += countFrom(root->right, target - root->val);

    return count;
}

int pathSum(struct TreeNode* root, int targetSum) {
    if (root == NULL)
        return 0;

    return countFrom(root, targetSum)
         + pathSum(root->left, targetSum)
         + pathSum(root->right, targetSum);
}
