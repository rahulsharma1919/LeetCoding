
class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        long long maxSum = 0, minSum = 0;
        stack<int> st;

        // Calculate contribution as maximum
        for (int i = 0; i <= n; i++) {
            while (!st.empty() && (i == n || nums[st.top()] < nums[i])) {
                int j = st.top();
                st.pop();

                int left = st.empty() ? -1 : st.top();

                maxSum += 1LL * nums[j] * (j - left) * (i - j);
            }
            st.push(i);
        }

        while (!st.empty())
            st.pop();

        // Calculate contribution as minimum
        for (int i = 0; i <= n; i++) {
            while (!st.empty() && (i == n || nums[st.top()] > nums[i])) {
                int j = st.top();
                st.pop();

                int left = st.empty() ? -1 : st.top();

                minSum += 1LL * nums[j] * (j - left) * (i - j);
            }
            st.push(i);
        }

        return maxSum - minSum;
    }
};
