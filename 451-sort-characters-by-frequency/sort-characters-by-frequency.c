#include <stdlib.h>
#include <string.h>

char* frequencySort(char* s)
{
    int n = strlen(s);
    int buck[128][2] = {0};

    for(int i = 0; i < n; i++)
    {
        int c = (int)s[i];
        buck[c][0] = c;
        buck[c][1]++;
    }

    char *ans = malloc(n + 1);
    int k = 0;

    for(int i = n; i >= 1; i--)
    {
        for(int j = 0; j < 128; j++)
        {
            if(buck[j][1] == i)
            {
                for(int x = 0; x < i; x++)
                    ans[k++] = (char)buck[j][0];
            }
        }
    }

    ans[k] = '\0';
    return ans;
}