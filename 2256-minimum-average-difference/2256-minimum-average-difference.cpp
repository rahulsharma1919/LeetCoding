
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();

        long long total = 0;
        for (int x : nums)
            total += x;

        long long prefix = 0;
        long long minDiff = LLONG_MAX;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            prefix += nums[i];

            long long leftAvg = prefix / (i + 1);

            long long rightSum = total - prefix;
            long long rightAvg = (i == n - 1) ? 0 : rightSum / (n - i - 1);

            long long diff = abs(leftAvg - rightAvg);

            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
};