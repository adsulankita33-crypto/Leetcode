/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int amountOfTime(TreeNode* root, int start) {
        if(root==NULL){
            return 0;
        }
        unordered_map<TreeNode*,TreeNode*>parent;
        queue<TreeNode*>q;
        q.push(root);
        TreeNode*target=NULL;
        while(!q.empty()){
            TreeNode*curr=q.front();
            q.pop();
            if(curr->val==start){
                target=curr;
            }
            if(curr->left){
                parent[curr->left]=curr;
                q.push(curr->left);
            }
            if(curr->right){
                parent[curr->right]=curr;
                q.push(curr->right);
            }
        }
        unordered_set<TreeNode*>visited;
        q.push(target);
        int time=-1;
        visited.insert(target);
        while(!q.empty()){
            int currsize=q.size();
            time++;
            for(int i=0;i<currsize;i++){
                TreeNode*curr=q.front();
                q.pop();
                if(curr->left && !visited.count(curr->left)){
                    visited.insert(curr->left);
                    q.push(curr->left);
                }
                if(curr->right && !visited.count(curr->right)){
                    visited.insert(curr->right);
                    q.push(curr->right);
                }
                if(parent.count(curr) && !visited.count(parent[curr])){
                    visited.insert(parent[curr]);
                    q.push(parent[curr]);
                }
            }
        }
        return time;
    }
};