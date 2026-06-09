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
    void list(TreeNode* node, vector<int> &arr)
    {
        if(node==nullptr) return;
        arr.push_back(node->val);
        list(node->left, arr);
        list(node->right, arr);
    }
    vector<int> preorderTraversal(TreeNode* root) {
        vector<int> ans;
        list(root, ans);
        return ans;
    }
};
