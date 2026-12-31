
class Solution {
    public int maximumGap(int[] nums) {
        int n = nums.length;

        if(n < 2) return 0;

        int min = nums[0], max = nums[0];

        for(int i = 1; i < n; i++) {
            min = Math.min(min, nums[i]);
            max = Math.max(max, nums[i]);
        }

        if(min == max) return 0;

        int width = (int)Math.ceil((double)(max - (long)min) / (n - 1));
        int k = (int)((max - (long)min) / width) + 1;

        int[][] buck = new int[k][2];
        int[] count = new int[k];

        for(int i = 0; i < n; i++) {
            int idx = (int)((nums[i] - (long)min) / width);

            if(count[idx] == 0) {
                buck[idx][0] = nums[i];
                buck[idx][1] = nums[i];
            } else {
                buck[idx][0] = Math.min(buck[idx][0], nums[i]);
                buck[idx][1] = Math.max(buck[idx][1], nums[i]);
            }

            count[idx]++;
        }

        int ans = 0, prev = min;

        for(int i = 0; i < k; i++) {
            if(count[i] > 0) {
                ans = Math.max(ans, buck[i][0] - prev);
                prev = buck[i][1];
            }
        }

        return ans;
    }
}
