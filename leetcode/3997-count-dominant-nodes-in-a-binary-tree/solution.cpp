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
    int countDominantNodes(TreeNode* root) {
        int ans=0;
        fnc(root, ans);
        return ans;
    }

private:
    int fnc(TreeNode* curr, int& count) {
        if(!curr) return 0;
        int lmx=fnc(curr->left, count), rmx=fnc(curr->right, count), smx=max({curr->val, lmx, rmx});
        if(curr->val==smx) count++;        
        return smx;
    }
};
