
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int matched = 0, replaced = 0;

        for (char c : t) {
            int prevMatched = matched;
            int prevReplaced = replaced;

            // Match without using replacement
            if (prevMatched < n && s[prevMatched] == c)
                matched++;

            // Match after replacement has already been used
            if (prevReplaced < n && s[prevReplaced] == c)
                replaced = prevReplaced + 1;

            // Use the replacement at the current character
            if (prevMatched < n)
                replaced = max(replaced, prevMatched + 1);
        }

        return matched == n || replaced == n;
    }
};
