class Solution {
public:
    int flipLights(int n, int presses) {
        n = min(n, 6);

        int start = (1 << n) - 1;

        vector<int> mask(4, 0);

        for (int i = 0; i < n; i++) {
            mask[0] |= (1 << i);

            if ((i + 1) % 2 == 0)
                mask[1] |= (1 << i);

            if ((i + 1) % 2 == 1)
                mask[2] |= (1 << i);

            if (i % 3 == 0)
                mask[3] |= (1 << i);
        }

        unordered_set<int> curr = {start};

        for (int p = 0; p < presses; p++) {
            unordered_set<int> next;

            for (int state : curr) {
                for (int m : mask) {
                    next.insert(state ^ m);
                }
            }

            curr = next;
        }

        return curr.size();
    }
};