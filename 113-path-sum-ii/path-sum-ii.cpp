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
    void solve(TreeNode*root,int targetSum,vector<int>&ans,vector<vector<int>>&path){
        if(root==NULL){
            return ;
        }
        ans.push_back(root->val);
        if(root->left==NULL && root->right==NULL){
            int sum=0;
            for(int x:ans){
                sum+=x;
            }
            if(sum==targetSum){
                path.push_back(ans);
            }
        }
        else{
            solve(root->left,targetSum,ans,path);
            solve(root->right,targetSum,ans,path);
        }
        ans.pop_back();
    }
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        vector<int>ans;
        vector<vector<int>>path;
        solve(root,targetSum,ans,path);
        return path;
    }
};