#include <stdlib.h>
#include <stdbool.h>

#define SIZE 200003

struct node {
    int key;
    int val;
    int used;
};

int getIdx(int num, int width)
{
    if(num < 0)
        return (num + 1) / width - 1;

    return num / width;
}

int hash(int key)
{
    int h = key % SIZE;
    if(h < 0) h += SIZE;
    return h;
}

bool containsNearbyAlmostDuplicate(int* nums, int n, int indexDiff, int valueDiff)
{
    if(indexDiff <= 0 || valueDiff < 0)
        return false;

    struct node buck[SIZE] = {0};
    int width = valueDiff + 1;

    for(int i = 0; i < n; i++)
    {
        int idx = getIdx(nums[i], width);

        for(int j = idx - 1; j <= idx + 1; j++)
        {
            int h = hash(j);

            while(buck[h].used != 0)
            {
                if(buck[h].used == 1 && buck[h].key == j)
                {
                    if(abs(nums[i] - buck[h].val) <= valueDiff)
                        return true;
                    break;
                }

                h = (h + 1) % SIZE;
            }
        }

        int h = hash(idx);

        while(buck[h].used == 1)
            h = (h + 1) % SIZE;

        buck[h].key = idx;
        buck[h].val = nums[i];
        buck[h].used = 1;

        if(i >= indexDiff)
        {
            int old = getIdx(nums[i - indexDiff], width);
            h = hash(old);

            while(buck[h].used != 0)
            {
                if(buck[h].used == 1 && buck[h].key == old)
                {
                    buck[h].used = 2;
                    break;
                }
                h = (h + 1) % SIZE;
            }
        }
    }

    return false;
}