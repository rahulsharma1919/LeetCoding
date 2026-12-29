
class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        int total = 1 << n;
        const long long NEG = LLONG_MIN;

        vector<int> prereq(n, 0);

        for (auto& e : edges) {
            int u = e[0];
            int v = e[1];
            prereq[v] |= (1 << u);
        }

        vector<long long> dp(total, NEG);
        dp[0] = 0;

        for (int mask = 0; mask < total; mask++) {
            if (dp[mask] == NEG)
                continue;

            int pos = __builtin_popcount((unsigned int)mask) + 1;

            for (int i = 0; i < n; i++) {
                // Skip nodes already processed.
                if (mask & (1 << i))
                    continue;

                // All prerequisites must be processed.
                if ((prereq[i] & mask) != prereq[i])
                    continue;

                int newMask = mask | (1 << i);

                long long profit = dp[mask] + 1LL * score[i] * pos;

                dp[newMask] = max(dp[newMask], profit);
            }
        }

        return (int)dp[total - 1];
    }
};
