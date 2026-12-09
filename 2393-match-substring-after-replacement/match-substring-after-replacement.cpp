
class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        
        bool mp[128][128] = {false};

        // Store all allowed replacements
        for (auto &p : mappings) {
            mp[p[0]][p[1]] = true;
        }

        int n = s.length();
        int m = sub.length();

        // Check every possible window in s
        for (int i = 0; i <= n - m; i++) {

            bool flag = true;

            for (int j = 0; j < m; j++) {

                char a = sub[j];
                char b = s[i + j];

                // Characters must be equal or replaceable
                if (a != b && !mp[a][b]) {
                    flag = false;
                    break;
                }
            }

            if (flag) {
                return true;
            }
        }

        return false;
    }
};
