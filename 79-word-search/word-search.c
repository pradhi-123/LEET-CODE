
int dfs(char** board, int rows, int cols, char* word,
        int r, int c, int index) {

    if (word[index] == '\0')
        return 1;

    if (r < 0 || c < 0 || r >= rows || c >= cols)
        return 0;

    if (board[r][c] != word[index])
        return 0;

    char temp = board[r][c];
    board[r][c] = '#';

    int found =
        dfs(board, rows, cols, word, r + 1, c, index + 1) ||
        dfs(board, rows, cols, word, r - 1, c, index + 1) ||
        dfs(board, rows, cols, word, r, c + 1, index + 1) ||
        dfs(board, rows, cols, word, r, c - 1, index + 1);

    board[r][c] = temp;

    return found;
}

bool exist(char** board, int boardSize, int* boardColSize,
           char* word) {

    int rows = boardSize;
    int cols = boardColSize[0];

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (dfs(board, rows, cols, word, i, j, 0))
                return true;
        }
    }

    return false;
}
