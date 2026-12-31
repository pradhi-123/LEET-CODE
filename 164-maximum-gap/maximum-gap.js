
var maximumGap = function(nums) {
    let n = nums.length;

    if(n < 2) return 0;

    let min = Math.min(...nums);
    let max = Math.max(...nums);

    if(min === max) return 0;

    let width = Math.ceil((max - min) / (n - 1));
    let k = Math.floor((max - min) / width) + 1;

    let buck = Array.from({length: k}, () => [0, 0]);
    let count = new Array(k).fill(0);

    for(let i = 0; i < n; i++) {
        let idx = Math.floor((nums[i] - min) / width);

        if(count[idx] === 0) {
            buck[idx][0] = nums[i];
            buck[idx][1] = nums[i];
        } 
        else {
            buck[idx][0] = Math.min(buck[idx][0], nums[i]);
            buck[idx][1] = Math.max(buck[idx][1], nums[i]);
        }

        count[idx]++;
    }

    let ans = 0;
    let prev = min;

    for(let i = 0; i < k; i++) {
        if(count[i] > 0) {
            ans = Math.max(ans, buck[i][0] - prev);
            prev = buck[i][1];
        }
    }

    return ans;
};
