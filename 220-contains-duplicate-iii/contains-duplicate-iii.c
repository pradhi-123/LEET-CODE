#include <stdlib.h>
#include <stdbool.h>

#define SIZE 200003

struct Bucket {
    int key, val, used;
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

bool search(struct Bucket b[], int key, int num, int diff)
{
    int h = hash(key);

    while(b[h].used)
    {
        if(b[h].used == 1 && b[h].key == key)
            return abs(num - b[h].val) <= diff;

        h = (h + 1) % SIZE;
    }
    return false;
}

void insert(struct Bucket b[], int key, int num)
{
    int h = hash(key);

    while(b[h].used == 1)
        h = (h + 1) % SIZE;

    b[h].key = key;
    b[h].val = num;
    b[h].used = 1;
}

bool containsNearbyAlmostDuplicate(int* nums, int n, int indexDiff, int valueDiff)
{
    if(indexDiff <= 0 || valueDiff < 0) return false;

    struct Bucket b[SIZE] = {0};
    int width = valueDiff + 1;

    for(int i = 0; i < n; i++)
    {
        int idx = getIdx(nums[i], width);

        if(search(b, idx, nums[i], valueDiff) ||
           search(b, idx-1, nums[i], valueDiff) ||
           search(b, idx+1, nums[i], valueDiff))
            return true;

        insert(b, idx, nums[i]);

        if(i >= indexDiff)
        {
            int old = getIdx(nums[i-indexDiff], width);
            int h = hash(old);

            while(b[h].used)
            {
                if(b[h].used == 1 && b[h].key == old)
                {
                    b[h].used = 2;
                    break;
                }
                h = (h+1) % SIZE;
            }
        }
    }
    return false;
}