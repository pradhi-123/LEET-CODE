
bool dfs(char** board, int m, int n, int i, int j, char* word, int k) {
    if (word[k] == '\0')
        return true;

    if (i < 0 || j < 0 || i >= m || j >= n ||
        board[i][j] != word[k])
        return false;

    char temp = board[i][j];
    board[i][j] = '#';

    bool found =
        dfs(board, m, n, i+1, j, word, k+1) ||
        dfs(board, m, n, i-1, j, word, k+1) ||
        dfs(board, m, n, i, j+1, word, k+1) ||
        dfs(board, m, n, i, j-1, word, k+1);

    board[i][j] = temp;

    return found;
}

bool exist(char** board, int boardSize, int* boardColSize, char* word) {
    int m = boardSize;
    int n = boardColSize[0];

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (dfs(board, m, n, i, j, word, 0))
                return true;
        }
    }

    return false;
}
