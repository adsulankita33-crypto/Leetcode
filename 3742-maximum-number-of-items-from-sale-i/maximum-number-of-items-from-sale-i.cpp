class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        vector<int> freeCount(n, 0);

        // Calculate free items
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i != j && items[j][0] % items[i][0] == 0) {
                    freeCount[i]++;
                }
            }
        }

        vector<int> dp(budget + 1, 0);

        // Process each item type
        for (int i = 0; i < n; i++) {
            int price = items[i][1];
            int value = 1 + freeCount[i];

            vector<int> prev = dp;
            vector<int> take(budget + 1, -1000000000);

            for (int b = price; b <= budget; b++) {

                // Buy first copy and receive free items
                take[b] = max(
                    take[b],
                    prev[b - price] + value
                );

                // Buy additional copies
                take[b] = max(
                    take[b],
                    take[b - price] + 1
                );
            }

            // Update DP after processing current item
            for (int b = 0; b <= budget; b++) {
                dp[b] = max(prev[b], take[b]);
            }
        }

        return dp[budget];
    }
};