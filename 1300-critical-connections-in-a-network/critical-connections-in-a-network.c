
#include <stdlib.h>

int** criticalConnections(int n, int** connections,
                          int connectionsSize, int* connectionsColSize,
                          int* returnSize, int** returnColumnSizes) {

    int *head = malloc(n * sizeof(int));
    int *to = malloc(2 * connectionsSize * sizeof(int));
    int *next = malloc(2 * connectionsSize * sizeof(int));

    int *disc = calloc(n, sizeof(int));
    int *low = malloc(n * sizeof(int));
    int *parent = malloc(n * sizeof(int));
    int *parentEdge = malloc(n * sizeof(int));
    int *iter = malloc(n * sizeof(int));
    int *stack = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++)
        head[i] = -1;

    for (int i = 0; i < connectionsSize; i++) {
        int u = connections[i][0];
        int v = connections[i][1];

        int e = 2 * i;

        to[e] = v;
        next[e] = head[u];
        head[u] = e;

        to[e + 1] = u;
        next[e + 1] = head[v];
        head[v] = e + 1;
    }

    int** ans = malloc((connectionsSize > 0 ? connectionsSize : 1)
                       * sizeof(int*));

    int count = 0;
    int timer = 0;

    for (int i = 0; i < n; i++)
        parent[i] = -1;

    for (int start = 0; start < n; start++) {

        if (disc[start])
            continue;

        int top = 0;
        stack[top++] = start;

        disc[start] = low[start] = ++timer;
        iter[start] = head[start];

        while (top > 0) {

            int u = stack[top - 1];

            if (iter[u] != -1) {

                int e = iter[u];
                iter[u] = next[e];

                if (e == parentEdge[u])
                    continue;

                int v = to[e];

                if (!disc[v]) {

                    parent[v] = u;
                    parentEdge[v] = e ^ 1;

                    disc[v] = low[v] = ++timer;
                    iter[v] = head[v];

                    stack[top++] = v;
                }
                else {
                    if (disc[v] < low[u])
                        low[u] = disc[v];
                }

            }
            else {

                top--;

                if (parent[u] != -1) {

                    int p = parent[u];

                    if (low[u] < low[p])
                        low[p] = low[u];

                    if (low[u] > disc[p]) {

                        ans[count] = malloc(2 * sizeof(int));

                        ans[count][0] = p;
                        ans[count][1] = u;

                        count++;
                    }
                }
            }
        }
    }

    *returnSize = count;

    *returnColumnSizes = malloc((count > 0 ? count : 1)
                                * sizeof(int));

    for (int i = 0; i < count; i++)
        (*returnColumnSizes)[i] = 2;

    free(head);
    free(to);
    free(next);
    free(disc);
    free(low);
    free(parent);
    free(parentEdge);
    free(iter);
    free(stack);

    return ans;
}
