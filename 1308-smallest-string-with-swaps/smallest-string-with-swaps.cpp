
class Solution {
public:
    vector<int> parent, rank;

    int find(int x) {
        if (parent[x] == x) {
            return x;
        }

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        int u = find(a);
        int v = find(b);

        if (u == v) {
            return;
        }

        if (rank[u] < rank[v]) {
            parent[u] = v;
        }
        else if (rank[u] > rank[v]) {
            parent[v] = u;
        }
        else {
            parent[v] = u;
            rank[u]++;
        }
    }

    string smallestStringWithSwaps(string s,
                                   vector<vector<int>>& pairs) {

        int n = s.size();

        parent.resize(n);
        rank.resize(n, 0);

        // Initially every index is its own parent
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Connect indices
        for (auto p : pairs) {
            unite(p[0], p[1]);
        }

        // Group characters according to components
        unordered_map<int, vector<char>> mp;

        for (int i = 0; i < n; i++) {
            int root = find(i);
            mp[root].push_back(s[i]);
        }

        // Sort characters in each component
        for (auto &it : mp) {
            sort(it.second.begin(), it.second.end());
            reverse(it.second.begin(), it.second.end());
        }

        // Construct smallest string
        for (int i = 0; i < n; i++) {
            int root = find(i);

            s[i] = mp[root].back();
            mp[root].pop_back();
        }

        return s;
    }
};
