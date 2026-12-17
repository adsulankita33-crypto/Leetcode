
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        if (n <= 2) return n;

        vector<int> left(n, 2), right(n, 2);

        for (int i = 2; i < n; i++) {
            if ((long long)nums[i] - nums[i - 1] ==
                (long long)nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }

        for (int i = n - 3; i >= 0; i--) {
            if ((long long)nums[i + 1] - nums[i] ==
                (long long)nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 2;

        for (int i = 0; i < n; i++) {
            ans = max(ans, left[i]);
            ans = max(ans, right[i]);
        }

        // Replace first element
        for (int i = 2; i < n; i++) {
            int d = nums[i] - nums[i - 1];
            ans = max(ans, left[i - 1] + 1);
        }

        // Replace last element
        for (int i = 0; i < n - 2; i++) {
            ans = max(ans, right[i + 1] + 1);
        }

        // Replace middle element
        for (int i = 1; i < n - 1; i++) {
            long long sum = (long long)nums[i - 1] + nums[i + 1];

            if (sum % 2 != 0) continue;

            long long d = sum / 2;

            int l = 1, r = 1;

            if (i >= 2 &&
                (long long)nums[i - 1] - nums[i - 2] == d - nums[i - 1]) {
                l = left[i - 1];
            }

            if (i + 2 < n &&
                (long long)nums[i + 2] - nums[i + 1] == nums[i + 1] - d) {
                r = right[i + 1];
            }

            ans = max(ans, l + r + 1);
        }

        return min(ans, n);
    }
};
