
class Solution:
    def maximumGap(self, nums):
        n = len(nums)

        if n < 2:
            return 0

        min_val = min(nums)
        max_val = max(nums)

        if min_val == max_val:
            return 0

        width = (max_val - min_val + n - 2) // (n - 1)
        k = (max_val - min_val) // width + 1

        buck = [[0, 0] for i in range(k)]
        count = [0] * k

        for i in range(n):
            idx = (nums[i] - min_val) // width

            if count[idx] == 0:
                buck[idx][0] = nums[i]
                buck[idx][1] = nums[i]
            else:
                buck[idx][0] = min(buck[idx][0], nums[i])
                buck[idx][1] = max(buck[idx][1], nums[i])

            count[idx] += 1

        ans = 0
        prev = min_val

        for i in range(k):
            if count[i] > 0:
                ans = max(ans, buck[i][0] - prev)
                prev = buck[i][1]

        return ans
