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
    int minDepth(TreeNode* root) {
        if(root == nullptr) return 0;
int mx = 0;
    queue<TreeNode*>q;
        q.push(root);
        bool f = false;
        while(q.size()>0){
        int n = q.size();
        mx++;
        for(int i = 0;i<n;i++){
        TreeNode* temp = q.front();
        q.pop();
        if(temp->left==NULL && temp->right==NULL){f = true;break;}
        if(temp->left){q.push(temp->left);}
        if(temp->right){q.push(temp->right);}

        }
        if(f){break;}
        }
        return mx;
    }
};
