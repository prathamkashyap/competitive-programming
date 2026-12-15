void findCommon(struct Node* r1, struct Node* r2, int res[], int* resSize) {
    const int MAXN = 100005;
    struct Node** s1 = (struct Node**)malloc(MAXN * sizeof(struct Node*));
    struct Node** s2 = (struct Node**)malloc(MAXN * sizeof(struct Node*));
    int t1 = 0, t2 = 0;
    struct Node *a = r1, *b = r2;
    int k = 0;

    while (1) {
        // Push left spines so each stack top is the next inorder node
        while (a) { s1[t1++] = a; a = a->left; }
        while (b) { s2[t2++] = b; b = b->left; }

        if (t1 == 0 || t2 == 0) break;

        struct Node *x = s1[t1 - 1], *y = s2[t2 - 1];
        if (x->data == y->data) {
            res[k++] = x->data;
            t1--; t2--;
            a = x->right;
            b = y->right;
        } else if (x->data < y->data) {
            t1--;
            a = x->right;
        } else {
            t2--;
            b = y->right;
        }
    }

    *resSize = k;
    free(s1);
    free(s2);
}