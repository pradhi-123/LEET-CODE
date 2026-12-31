#include <stdlib.h>
#include <stdbool.h>

#define SIZE 200003

struct Bucket {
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
    int idx = key % SIZE;

    if(idx < 0)
        idx += SIZE;

    return idx;
}

bool search(struct Bucket buck[], int idx, int num, int valueDiff)
{
    int h = hash(idx);

    while(buck[h].used != 0)
    {
        if(buck[h].used == 1 && buck[h].key == idx)
            return llabs((long long)num - buck[h].val) <= valueDiff;

        h = (h + 1) % SIZE;
    }

    return false;
}

void insert(struct Bucket buck[], int idx, int num)
{
    int h = hash(idx);
    int del = -1;

    while(buck[h].used != 0)
    {
        if(buck[h].used == 2 && del == -1)
            del = h;

        if(buck[h].used == 1 && buck[h].key == idx)
        {
            buck[h].val = num;
            return;
        }

        h = (h + 1) % SIZE;
    }

    if(del != -1)
        h = del;

    buck[h].key = idx;
    buck[h].val = num;
    buck[h].used = 1;
}

void removeBucket(struct Bucket buck[], int idx)
{
    int h = hash(idx);

    while(buck[h].used != 0)
    {
        if(buck[h].used == 1 && buck[h].key == idx)
        {
            buck[h].used = 2;
            return;
        }

        h = (h + 1) % SIZE;
    }
}

bool containsNearbyAlmostDuplicate(int* nums, int numsSize, int indexDiff, int valueDiff)
{
    if(indexDiff <= 0 || valueDiff < 0)
        return false;

    int width = valueDiff + 1;

    struct Bucket buck[SIZE] = {0};

    for(int i = 0; i < numsSize; i++)
    {
        int idx = getIdx(nums[i], width);

        if(search(buck, idx, nums[i], valueDiff) ||
           search(buck, idx - 1, nums[i], valueDiff) ||
           search(buck, idx + 1, nums[i], valueDiff))
            return true;

        insert(buck, idx, nums[i]);

        if(i >= indexDiff)
        {
            int oldIdx = getIdx(nums[i - indexDiff], width);
            removeBucket(buck, oldIdx);
        }
    }

    return false;
}