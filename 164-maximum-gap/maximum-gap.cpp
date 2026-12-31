
class Solution {
public:
    int maximumGap(vector<int>& nums) {
        int n = nums.size();

        if(n < 2) return 0;

        int minVal = nums[0], maxVal = nums[0];

        for(int i = 1; i < n; i++) {
            minVal = min(minVal, nums[i]);
            maxVal = max(maxVal, nums[i]);
        }

        if(minVal == maxVal) return 0;

        int width = ((long long)maxVal - minVal + n - 2) / (n - 1);
        int k = ((long long)maxVal - minVal) / width + 1;

        vector<vector<int>> buck(k, vector<int>(2));
        vector<int> count(k, 0);

        for(int i = 0; i < n; i++) {
            int idx = ((long long)nums[i] - minVal) / width;

            if(count[idx] == 0) {
                buck[idx][0] = nums[i];
                buck[idx][1] = nums[i];
            }
            else {
                buck[idx][0] = min(buck[idx][0], nums[i]);
                buck[idx][1] = max(buck[idx][1], nums[i]);
            }

            count[idx]++;
        }

        int ans = 0, prev = minVal;

        for(int i = 0; i < k; i++) {
            if(count[i] > 0) {
                ans = max(ans, buck[i][0] - prev);
                prev = buck[i][1];
            }
        }

        return ans;
    }
};
