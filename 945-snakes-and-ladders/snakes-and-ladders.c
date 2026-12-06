
int snakesAndLadders(int** board, int boardSize, int* boardColSize) {
    int n = boardSize;
    int total = n * n;

    int dist[1001];
    int q[1001];

    for (int i = 1; i <= total; i++)
        dist[i] = -1;

    int front = 0, rear = 0;

    q[rear++] = 1;
    dist[1] = 0;

    while (front < rear) {
        int curr = q[front++];

        if (curr == total)
            return dist[curr];

        for (int dice = 1; dice <= 6 && curr + dice <= total; dice++) {
            int next = curr + dice;

            int r = n - 1 - (next - 1) / n;
            int c = (next - 1) % n;

            if ((n - 1 - r) % 2 == 1)
                c = n - 1 - c;

            if (board[r][c] != -1)
                next = board[r][c];

            if (dist[next] == -1) {
                dist[next] = dist[curr] + 1;
                q[rear++] = next;
            }
        }
    }

    return -1;
}
