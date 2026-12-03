
class Solution {
public:

    vector<int> topologicalSort(
        vector<vector<int>>& adj,
        vector<int>& indegree,
        int n
    ) {
        queue<int> q;
        vector<int> ans;

        // Find nodes having indegree 0
        for(int i = 0; i < n; i++) {
            if(indegree[i] == 0) {
                q.push(i);
            }
        }

        // BFS
        while(!q.empty()) {

            int node = q.front();
            q.pop();

            ans.push_back(node);

            for(int neighbour : adj[node]) {

                indegree[neighbour]--;

                if(indegree[neighbour] == 0) {
                    q.push(neighbour);
                }
            }
        }

        // Cycle detection
        if(ans.size() != n) {
            return {};
        }

        return ans;
    }

    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {

        // Step 1: Assign unique groups to ungrouped items

        for(int i = 0; i < n; i++) {

            if(group[i] == -1) {
                group[i] = m;
                m++;
            }
        }

        // Step 2: Create two graphs

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Step 3: Build both graphs

        for(int i = 0; i < n; i++) {

            for(int prev : beforeItems[i]) {

                // Item dependency
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                // Group dependency
                if(group[prev] != group[i]) {

                    groupGraph[group[prev]].push_back(group[i]);

                    groupIndegree[group[i]]++;
                }
            }
        }

        // Step 4: Topological sort of groups

        vector<int> sortedGroups =
            topologicalSort(groupGraph, groupIndegree, m);

        if(sortedGroups.empty()) {
            return {};
        }

        // Step 5: Topological sort of items

        vector<int> sortedItems =
            topologicalSort(itemGraph, itemIndegree, n);

        if(sortedItems.empty()) {
            return {};
        }

        // Step 6: Store items group-wise

        vector<vector<int>> groupItems(m);

        for(int item : sortedItems) {

            groupItems[group[item]].push_back(item);
        }

        // Step 7: Build final answer

        vector<int> ans;

        for(int g : sortedGroups) {

            for(int item : groupItems[g]) {

                ans.push_back(item);
            }
        }

        return ans;
    }
};
