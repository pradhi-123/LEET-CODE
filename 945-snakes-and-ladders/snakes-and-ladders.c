
int snakesAndLadders(int** board, int boardSize, int* boardColSize) {
    int n = boardSize;
    int total = n * n;

    int dist[total + 1];
    int queue[total + 1];

    for (int i = 1; i <= total; i++)
        dist[i] = -1;

    int front = 0, rear = 0;

    queue[rear++] = 1;
    dist[1] = 0;

    while (front < rear) {
        int curr = queue[front++];

        if (curr == total)
            return dist[curr];

        for (int dice = 1; dice <= 6; dice++) {
            int next = curr + dice;

            if (next > total)
                break;

            int r = (next - 1) / n;
            int c = (next - 1) % n;

            int row = n - 1 - r;

            if (r % 2 == 1)
                c = n - 1 - c;

            int dest = board[row][c];

            if (dest != -1)
                next = dest;

            if (dist[next] == -1) {
                dist[next] = dist[curr] + 1;
                queue[rear++] = next;
            }
        }
    }

    return -1;
}
