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
    void solve(TreeNode*root,string path,vector<string>&arr){
        if(root==NULL){
            return ;
        }
        if(path.empty()){
            path=to_string(root->val);
        }
        else{
            path+="->"+to_string(root->val);
        }
        if(root->left==NULL && root->right==NULL){
            arr.push_back(path);
            return ;
        }
        solve(root->left,path,arr);
        solve(root->right,path,arr);
    }
    vector<string> binaryTreePaths(TreeNode* root) {
        vector<string>arr;
        solve(root,"",arr);
        return arr;
    }
};