
class Solution {
public:
    vector<int> topoSort(vector<vector<int>>& adj, vector<int>& indegree,
                         vector<int> nodes) {
        queue<int> q;

        for (int node : nodes) {
            if (indegree[node] == 0)
                q.push(node);
        }

        vector<int> result;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            result.push_back(node);

            for (int nei : adj[node]) {
                indegree[nei]--;

                if (indegree[nei] == 0)
                    q.push(nei);
            }
        }

        if (result.size() != nodes.size())
            return {};

        return result;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Give every ungrouped item its own group.
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        // Build group and item graphs.
        vector<vector<int>> groupAdj(m);
        vector<vector<int>> itemAdj(n);

        vector<int> groupIndegree(m, 0);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> itemsInGroup(m);

        for (int i = 0; i < n; i++)
            itemsInGroup[group[i]].push_back(i);

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                if (group[prev] == group[i]) {
                    // Dependency within the same group.
                    itemAdj[prev].push_back(i);
                    itemIndegree[i]++;
                } else {
                    // Dependency between different groups.
                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Sort groups topologically.
        vector<int> allGroups(m);
        for (int i = 0; i < m; i++)
            allGroups[i] = i;

        vector<int> sortedGroups = topoSort(groupAdj, groupIndegree, allGroups);

        if (sortedGroups.empty())
            return {};

        // Sort items within each group and combine.
        vector<int> answer;

        for (int g : sortedGroups) {
            vector<int> sortedItems =
                topoSort(itemAdj, itemIndegree, itemsInGroup[g]);

            if (sortedItems.size() != itemsInGroup[g].size())
                return {};

            for (int item : sortedItems)
                answer.push_back(item);
        }

        return answer;
    }
};
