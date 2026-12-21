
class Solution {
public:
    int n, m;
    int dp[41][41][2001];

    bool solve(string &s1, string &s2, int i, int j, int diff) {

        if (i == n && j == m) {
            return diff == 0;
        }

        int &ans = dp[i][j][diff + 1000];

        if (ans != -1) {
            return ans;
        }

        ans = 0;

        // Case 1: Digit in s1
        if (i < n && isdigit(s1[i])) {

            int num = 0;

            for (int k = i; k < n && isdigit(s1[k]); k++) {

                num = num * 10 + (s1[k] - '0');

                if (solve(s1, s2, k + 1, j, diff + num)) {
                    return ans = 1;
                }
            }
        }

        // Case 2: Digit in s2
        if (j < m && isdigit(s2[j])) {

            int num = 0;

            for (int k = j; k < m && isdigit(s2[k]); k++) {

                num = num * 10 + (s2[k] - '0');

                if (solve(s1, s2, i, k + 1, diff - num)) {
                    return ans = 1;
                }
            }
        }

        // Case 3: Extra characters in s1
        if (diff > 0 && j < m && !isdigit(s2[j])) {

            if (solve(s1, s2, i, j + 1, diff - 1)) {
                return ans = 1;
            }
        }

        // Case 4: Extra characters in s2
        if (diff < 0 && i < n && !isdigit(s1[i])) {

            if (solve(s1, s2, i + 1, j, diff + 1)) {
                return ans = 1;
            }
        }

        // Case 5: Both characters match
        if (diff == 0 && i < n && j < m &&
            !isdigit(s1[i]) && !isdigit(s2[j]) &&
            s1[i] == s2[j]) {

            if (solve(s1, s2, i + 1, j + 1, 0)) {
                return ans = 1;
            }
        }

        return ans;
    }

    bool possiblyEquals(string s1, string s2) {

        n = s1.size();
        m = s2.size();

        memset(dp, -1, sizeof(dp));

        return solve(s1, s2, 0, 0, 0);
    }
};
