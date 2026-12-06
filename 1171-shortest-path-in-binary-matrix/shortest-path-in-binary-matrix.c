
int shortestPathBinaryMatrix(int** grid, int gridSize, int* gridColSize) {
    if (grid[0][0] != 0 || grid[gridSize-1][gridColSize[gridSize-1]-1] != 0)
        return -1;

    int n = gridSize;
    int m = gridColSize[0];

    int qx[10000], qy[10000], dist[100][100] = {0};
    int front = 0, rear = 0;

    int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

    qx[rear] = 0;
    qy[rear++] = 0;
    dist[0][0] = 1;

    while (front < rear) {
        int x = qx[front];
        int y = qy[front++];

        if (x == n-1 && y == m-1)
            return dist[x][y];

        for (int i = 0; i < 8; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx >= 0 && ny >= 0 && nx < n && ny < m &&
                grid[nx][ny] == 0 && dist[nx][ny] == 0) {

                dist[nx][ny] = dist[x][y] + 1;
                qx[rear] = nx;
                qy[rear++] = ny;
            }
        }
    }

    return -1;
}
