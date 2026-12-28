class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);
        
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int left = max(0, i - lights[i]);
                int right = min(n - 1, i + lights[i]);
                diff[left] += 1;
                diff[right + 1] -= 1;
            }
        }
        
        vector<bool> isLit(n, false);
        int active = 0;
        for (int i = 0; i < n; ++i) {
            active += diff[i];
            if (active > 0) {
                isLit[i] = true;
            }
        }
        
        int added = 0;
        int i = 0;
        while (i < n) {
            if (!isLit[i]) {
                added++;
                i += 3;
            } else {
                i++;
            }
        }
        
        return added;
    }
};
