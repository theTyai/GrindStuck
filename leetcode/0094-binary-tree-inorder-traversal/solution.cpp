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
    void list(TreeNode* root, vector<int> &arr){
        if(root==nullptr) return;
        list(root->left, arr);
        arr.push_back(root->val);
        list(root->right, arr);
    }
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> ans;
        list(root, ans);
        return ans;
    }
};
