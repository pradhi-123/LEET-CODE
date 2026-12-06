
void dfs(int node, int n, int** isConnected, int* visited)
{
    visited[node] = 1;

    for(int i = 0; i < n; i++)
    {
        if(isConnected[node][i] == 1 && !visited[i])
        {
            dfs(i, n, isConnected, visited);
        }
    }
}

int findCircleNum(int** isConnected, int isConnectedSize, int* isConnectedColSize)
{
    int n = isConnectedSize;
    int visited[n];

    for(int i = 0; i < n; i++)
        visited[i] = 0;

    int provinces = 0;

    for(int i = 0; i < n; i++)
    {
        if(!visited[i])
        {
            dfs(i, n, isConnected, visited);
            provinces++;
        }
    }

    return provinces;
}
