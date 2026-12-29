class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        // prereq[v] stores a bitmask of all nodes u that must come before v
        vector<int> prereq(n, 0);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            prereq[v] |= (1 << u);
        }

        int totalMasks = 1 << n;
        // dp[mask] = max profit using the subset of nodes represented by mask
        vector<int> dp(totalMasks, -1);
        dp[0] = 0;

        for (int mask = 0; mask < totalMasks; ++mask) {
            if (dp[mask] == -1) continue;

            // Next node will be placed at 1-based position: count of placed nodes + 1
            int pos = __builtin_popcount(mask) + 1;

            for (int v = 0; v < n; ++v) {
                // Skip if node v is already in the current subset
                if (mask & (1 << v)) continue;

                // Check if all prerequisites of v have already been placed
                if ((mask & prereq[v]) == prereq[v]) {
                    int nextMask = mask | (1 << v);
                    dp[nextMask] = max(dp[nextMask], dp[mask] + pos * score[v]);
                }
            }
        }

        return dp[totalMasks - 1];
    }
};
