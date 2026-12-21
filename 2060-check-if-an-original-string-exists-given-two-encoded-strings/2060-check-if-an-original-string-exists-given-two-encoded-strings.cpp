
class Solution {
public:
    unordered_map<string, bool> memo;

    bool dfs(int i, int j, int diff, string& s1, string& s2) {
        if (i == s1.size() && j == s2.size())
            return diff == 0;

        string key = to_string(i) + "," + to_string(j) + "," + to_string(diff);

        if (memo.count(key))
            return memo[key];

        bool ans = false;

        // Parse numbers from s1
        if (i < s1.size() && isdigit(s1[i])) {
            int num = 0;
            for (int p = i; p < s1.size() && p < i + 3 && isdigit(s1[p]); p++) {
                num = num * 10 + (s1[p] - '0');
                if (dfs(p + 1, j, diff + num, s1, s2))
                    return memo[key] = true;
            }
        }

        // Parse numbers from s2
        if (j < s2.size() && isdigit(s2[j])) {
            int num = 0;
            for (int p = j; p < s2.size() && p < j + 3 && isdigit(s2[p]); p++) {
                num = num * 10 + (s2[p] - '0');
                if (dfs(i, p + 1, diff - num, s1, s2))
                    return memo[key] = true;
            }
        }

        // s1 has unmatched characters
        if (diff > 0 && j < s2.size() && isalpha(s2[j])) {
            if (dfs(i, j + 1, diff - 1, s1, s2))
                return memo[key] = true;
        }

        // s2 has unmatched characters
        else if (diff < 0 && i < s1.size() && isalpha(s1[i])) {
            if (dfs(i + 1, j, diff + 1, s1, s2))
                return memo[key] = true;
        }

        // Both sides are aligned
        else if (diff == 0 && i < s1.size() && j < s2.size() &&
                 isalpha(s1[i]) && isalpha(s2[j]) && s1[i] == s2[j]) {
            if (dfs(i + 1, j + 1, 0, s1, s2))
                return memo[key] = true;
        }

        return memo[key] = false;
    }

    bool possiblyEquals(string s1, string s2) {
        memo.clear();
        return dfs(0, 0, 0, s1, s2);
    }
};
