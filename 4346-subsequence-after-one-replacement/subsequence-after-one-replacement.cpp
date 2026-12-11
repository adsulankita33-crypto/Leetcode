
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        vector<int> left(n + 1, -2);
        vector<int> right(n + 1, -2);

        left[0] = -1;

        // Match prefix
        int j = 0;

        for (int i = 0; i < n; i++) {
            if (left[i] == -2) break;

            while (j < m && t[j] != s[i]) {
                j++;
            }

            if (j == m) break;

            left[i + 1] = j;
            j++;
        }

        // Already a subsequence
        if (left[n] != -2) return true;

        right[n] = m;
        j = m - 1;

        // Match suffix
        for (int i = n - 1; i >= 0; i--) {
            if (right[i + 1] == -2) break;

            while (j >= 0 && t[j] != s[i]) {
                j--;
            }

            if (j < 0) break;

            right[i] = j;
            j--;
        }

        // Try replacing one character
        for (int i = 0; i < n; i++) {
            if (left[i] != -2 && right[i + 1] != -2 &&
                left[i] + 1 < right[i + 1]) {
                return true;
            }
        }

        return false;
    }
};
