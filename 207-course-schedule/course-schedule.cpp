class Solution {
public:
    bool dfs(int node,vector<int>&visited,vector<int>&recurpath,vector<vector<int>>&adj){
        visited[node]=1;
        recurpath[node]=1;
        for(int neightbour:adj[node]){
            if(!visited[neightbour]){
                if(dfs(neightbour,visited,recurpath,adj)){
                    return true;
                }
            }
            else if(recurpath[neightbour]){
                    return true;
                }
        }
        recurpath[node]=0;
        return false;
    }
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>>adj(numCourses);
        for(auto edge:prerequisites){
            int u=edge[0];
            int v=edge[1];
            adj[v].push_back(u);
        }
        vector<int>visited(numCourses,0);
        vector<int>recurpath(numCourses,0);
        for(int i=0;i<numCourses;i++){
            if(!visited[i]){
                if(dfs(i,visited,recurpath,adj)){
                    return false;
             }
        }
        
        }
      return true;
    }
};