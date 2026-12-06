
int dfs(char** board, int m, int n, char* word,
       int i, int j, int k)
{
    if(word[k] == '\0')
        return 1;

    if(i < 0 || j < 0 || i >= m || j >= n)
        return 0;

    if(board[i][j] != word[k])
        return 0;

    char temp = board[i][j];
    board[i][j] = '#';

    int found =
        dfs(board, m, n, word, i+1, j, k+1) ||
        dfs(board, m, n, word, i-1, j, k+1) ||
        dfs(board, m, n, word, i, j+1, k+1) ||
        dfs(board, m, n, word, i, j-1, k+1);

    board[i][j] = temp;

    return found;
}

bool exist(char** board, int boardSize, int* boardColSize, char* word)
{
    int m = boardSize;
    int n = boardColSize[0];

    for(int i = 0; i < m; i++)
    {
        for(int j = 0; j < n; j++)
        {
            if(dfs(board, m, n, word, i, j, 0))
                return true;
        }
    }

    return false;
}
