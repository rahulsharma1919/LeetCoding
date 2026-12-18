class Solution {
public:
    struct Line {
        long long m, b;

        long long get(long long x) const { return m * x + b; }
    };

    bool bad(const Line& a, const Line& b, const Line& c) {
        return (__int128)(b.b - a.b) * (b.m - c.m) >=
               (__int128)(c.b - b.b) * (a.m - b.m);
    }

    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<long long> sumNums(n + 1, 0);
        vector<long long> sumCost(n + 1, 0);

        for (int i = 0; i < n; i++) {
            sumNums[i + 1] = sumNums[i] + nums[i];
            sumCost[i + 1] = sumCost[i] + cost[i];
        }

        const long long INF = LLONG_MAX / 4;

        vector<long long> prev(n + 1, INF);
        prev[0] = 0;

        long long ans = INF;

        for (int q = 1; q <= n; q++) {
            deque<Line> hull;
            vector<long long> curr(n + 1, INF);

            for (int i = q; i <= n; i++) {
                int j = i - 1;

                // Add the transition corresponding to j.
                if (prev[j] != INF) {
                    Line line = {-sumCost[j], prev[j]};

                    while (hull.size() >= 2 &&
                           bad(hull[hull.size() - 2], hull.back(), line)) {
                        hull.pop_back();
                    }

                    hull.push_back(line);
                }

                // Query the minimum line value.
                if (!hull.empty()) {
                    long long x = sumNums[i] + 1LL * k * q;

                    while (hull.size() >= 2 &&
                           hull[0].get(x) >= hull[1].get(x)) {
                        hull.pop_front();
                    }

                    curr[i] = x * sumCost[i] + hull.front().get(x);
                }
            }

            // Compare every possible number of subarrays.
            ans = min(ans, curr[n]);
            prev = move(curr);
        }

        return ans;
    }
};
