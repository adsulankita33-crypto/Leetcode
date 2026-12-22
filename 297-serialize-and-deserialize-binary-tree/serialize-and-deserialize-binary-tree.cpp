/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Codec {
public:
    void solve(TreeNode*root,string &s){
        if(root==NULL){
            s+="N,";
            return ;
        }
        s+=to_string(root->val)+",";
        solve(root->left,s);
        solve(root->right,s);
    }
    string serialize(TreeNode* root) {
        string s="";
        solve(root,s);
        return s;
    }
    TreeNode*build(vector<string>&arr,int &index){
        if(arr[index]=="N"){
            index++;
            return NULL;
        }
        TreeNode*root=new TreeNode(stoi(arr[index]));
        index++;
        root->left=build(arr,index);
        root->right=build(arr,index);
        return root;
    }
    TreeNode* deserialize(string data) {
        vector<string>arr;
        string temp;
        stringstream ss(data);
        while(getline(ss,temp,',')){
            arr.push_back(temp);
        }
        int index=0;
        return build(arr,index);
    }
};

// Your Codec object will be instantiated and called as such:
// Codec ser, deser;
// TreeNode* ans = deser.deserialize(ser.serialize(root));