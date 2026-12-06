
int nearestExit(char** maze, int mazeSize, int* mazeColSize, int* entrance, int entranceSize) {
    int m = mazeSize;
    int n = mazeColSize[0];

    int q[10000][3];
    int front = 0, rear = 0;

    int dx[] = {-1,1,0,0};
    int dy[] = {0,0,-1,1};

    q[rear][0] = entrance[0];
    q[rear][1] = entrance[1];
    q[rear++][2] = 0;

    maze[entrance[0]][entrance[1]] = '+';

    while (front < rear) {
        int x = q[front][0];
        int y = q[front][1];
        int d = q[front++][2];

        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx >= 0 && ny >= 0 && nx < m && ny < n &&
                maze[nx][ny] == '.') {

                if (nx == 0 || ny == 0 || nx == m-1 || ny == n-1)
                    return d + 1;

                maze[nx][ny] = '+';

                q[rear][0] = nx;
                q[rear][1] = ny;
                q[rear++][2] = d + 1;
            }
        }
    }

    return -1;
}
