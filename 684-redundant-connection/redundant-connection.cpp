class Solution {
public:
    bool dfs(int node,int parent,vector<int>&visited,vector<vector<int>>&adj){
        visited[node]=1;
        if(node==parent){
            return true;
        }
        for(int neightbour:adj[node]){
            if(!visited[neightbour]){
                if(dfs(neightbour,parent,visited,adj)){
                    return true;
                }
            }
        }
        return false;
    }
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n=edges.size();
        vector<vector<int>>adj(n+1);
        for(auto edge:edges){
            int u=edge[0];
            int v=edge[1];
          vector<int>visited(n+1,0);
          if(dfs(u,v,visited,adj)){
            return edge;
          } 
          adj[u].push_back(v);
          adj[v].push_back(u);
        }
        return{};
    }
};