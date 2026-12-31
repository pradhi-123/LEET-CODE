
int maximumGap(int* nums, int numsSize)
{
    if(numsSize < 2)
        return 0;

    int min = nums[0], max = nums[0];

    for(int i = 1; i < numsSize; i++)
    {
        if(nums[i] < min)
            min = nums[i];

        if(nums[i] > max)
            max = nums[i];
    }

    if(min == max)
        return 0;

    int width = ((long long)max - min + numsSize - 2) / (numsSize - 1);

    int k = ((long long)max - min) / width + 1;

    int buck[k][2];
    int count[k];

    for(int i = 0; i < k; i++)
        count[i] = 0;
    for(int i = 0; i < numsSize; i++)
    {
        int idx = ((long long)nums[i] - min) / width;
        if(count[idx] == 0)
        {
            buck[idx][0] = nums[i];
            buck[idx][1] = nums[i];
        }
        else
        {
            if(nums[i] < buck[idx][0])
                buck[idx][0] = nums[i];

            if(nums[i] > buck[idx][1])
                buck[idx][1] = nums[i];
        }

        count[idx]++;
    }
    int ans = 0;
    int prev = min;
    for(int i = 0; i < k; i++)
    {
        if(count[i] > 0)
        {
            int gap = buck[i][0] - prev;
            if(gap > ans)
                ans = gap;
            prev = buck[i][1];
        }
    }
    return ans;
}