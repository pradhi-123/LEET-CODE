
struct Node* connect(struct Node* root) {
    struct Node* level = root;

    while (level != NULL) {
        struct Node dummy;
        dummy.next = NULL;

        struct Node* tail = &dummy;

        struct Node* curr = level;

        while (curr != NULL) {
            if (curr->left != NULL) {
                tail->next = curr->left;
                tail = tail->next;
            }

            if (curr->right != NULL) {
                tail->next = curr->right;
                tail = tail->next;
            }

            curr = curr->next;
        }

        level = dummy.next;
    }

    return root;
}
