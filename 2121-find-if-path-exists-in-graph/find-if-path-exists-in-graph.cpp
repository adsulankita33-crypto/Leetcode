class Solution {
public:
    bool validPath(int n, vector<vector<int>>& edges, int source, int destination) {
        vector<list<int>>adj(n);
        for(auto edge:edges){
            int u=edge[0];
            int v=edge[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        vector<int>visited(n,0);
        queue<int>q;
        visited[source]=1;
        q.push(source);
        while(!q.empty()){
            int node=q.front();
            q.pop();
            if(node==destination){
                return true;
            }
            for(int neightbour:adj[node]){
                if(!visited[neightbour]){
                    visited[neightbour]=1;
                    q.push(neightbour);
                }
            }
        }
        return false;
    }
};