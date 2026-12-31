#include <stdlib.h>
#include <string.h>

char* frequencySort(char* s)
{
    int n = strlen(s);
    int freq[128] = {0};
    int count[n + 1];
    char buck[n + 1][128];

    for(int i = 0; i <= n; i++)
        count[i] = 0;

    for(int i = 0; i < n; i++)
        freq[(unsigned char)s[i]]++;

    for(int i = 0; i < 128; i++)
    {
        if(freq[i] > 0)
        {
            int f = freq[i];
            buck[f][count[f]++] = (char)i;
        }
    }

    char *ans = malloc(n + 1);
    int k = 0;

    for(int i = n; i >= 1; i--)
    {
        for(int j = 0; j < count[i]; j++)
        {
            for(int x = 0; x < i; x++)
                ans[k++] = buck[i][j];
        }
    }

    ans[k] = '\0';
    return ans;
}