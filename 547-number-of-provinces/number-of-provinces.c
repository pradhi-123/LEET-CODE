void dfs(int** a, int n, int i, int* visited) {
    visited[i] = 1;

    for(int j = 0; j < n; j++) {
        if(a[i][j] == 1 && !visited[j]) {
            dfs(a, n, j, visited);
        }
    }
}

int findCircleNum(int** isConnected, int n, int* isConnectedColSize) {
    int visited[n];
    for(int i = 0; i < n; i++)
        visited[i] = 0;

    int count = 0;

    for(int i = 0; i < n; i++) {
        if(!visited[i]) {
            dfs(isConnected, n, i, visited);
            count++;
        }
    }

    return count;
}