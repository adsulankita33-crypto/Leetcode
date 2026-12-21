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
    unordered_map<int,int>mp;
    int preIndex=0;
    TreeNode*solve(vector<int>&preorder,int start,int end){
        if(start>end){
            return NULL;
        }
        int rootValue=preorder[preIndex];
        preIndex++;
        TreeNode*root=new TreeNode(rootValue);
        int index=mp[rootValue];
        root->left=solve(preorder,start,index-1);
        root->right=solve(preorder,index+1,end);
        return root;
    }
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        for(int i=0;i<inorder.size();i++){
            mp[inorder[i]]=i;
        }
        return solve(preorder,0,inorder.size()-1);
    }
};