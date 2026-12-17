/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Solution {
public:
    void printSubtree(TreeNode*root,int k,vector<int>&arr){
        if(root==NULL || k<0){
            return;
        }
        if(k==0){
            arr.push_back(root->val);
            return ;
        }
        printSubtree(root->left,k-1,arr);
        printSubtree(root->right,k-1,arr);
    }
    int NodesAtk(TreeNode*root,int k,TreeNode*target,vector<int>&arr){
        if(root==NULL){
            return -1;
        }
        if(root==target){
            printSubtree(root,k,arr);
            return 0;
        }
        int dl=NodesAtk(root->left,k,target,arr);
            if(dl!=-1){
                if(dl+1==k){
                    arr.push_back(root->val);
                }
                else{
                    printSubtree(root->right,k-dl-2,arr);
                }
                return 1+dl;
            }
        int dr=NodesAtk(root->right,k,target,arr);
            if(dr!=-1){
                if(dr+1==k){
                    arr.push_back(root->val);
                }
                else{
                    printSubtree(root->left,k-dr-2,arr);
                }
                 return 1+dr;
            }
        return -1;
    }
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        vector<int>arr;
        NodesAtk(root,k,target,arr);
        return arr;
    }
};