
int parent[1001];

int find(int x) {
    if (parent[x] != x)
        parent[x] = find(parent[x]);

    return parent[x];
}

int* findRedundantConnection(int** edges, int edgesSize,
                             int* edgesColSize, int* returnSize) {
    for (int i = 0; i <= edgesSize; i++)
        parent[i] = i;

    int* ans = malloc(2 * sizeof(int));

    for (int i = 0; i < edgesSize; i++) {
        int u = edges[i][0];
        int v = edges[i][1];

        int x = find(u);
        int y = find(v);

        if (x == y) {
            ans[0] = u;
            ans[1] = v;
            *returnSize = 2;
            return ans;
        }

        parent[x] = y;
    }

    *returnSize = 0;
    free(ans);
    return NULL;
}
