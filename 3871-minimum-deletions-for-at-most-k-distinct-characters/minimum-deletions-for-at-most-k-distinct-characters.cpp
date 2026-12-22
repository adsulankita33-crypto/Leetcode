class Solution {
public:
    int minDeletion(string s, int k) {

        int freq[26] = {0};

        // Step 1: Count frequency
        for(char ch : s) {
            freq[ch - 'a']++;
        }

        // Step 2: Collect non-zero frequencies
        vector<int> arr;

        for(int i = 0; i < 26; i++) {
            if(freq[i] > 0) {
                arr.push_back(freq[i]);
            }
        }

        int distinct = arr.size();

        // Step 3: Already satisfies condition
        if(distinct <= k) {
            return 0;
        }

        // Step 4: Sort in ascending order
        sort(arr.begin(), arr.end());

        // Step 5: Remove smallest frequencies
        int deletions = 0;
        int extra = distinct - k;

        for(int i = 0; i < extra; i++) {
            deletions += arr[i];
        }

        return deletions;
    }
};