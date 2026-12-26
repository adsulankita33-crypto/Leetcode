
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {

        bool on[101] = {false};

        // Toggle bulb status
        for(int i = 0; i < bulbs.size(); i++) {
            on[bulbs[i]] = !on[bulbs[i]];
        }

        // Store bulbs that are ON
        vector<int> ans;

        for(int i = 1; i <= 100; i++) {
            if(on[i] == true) {
                ans.push_back(i);
            }
        }

        return ans;
    }
};
