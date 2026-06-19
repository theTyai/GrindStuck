class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        if(!root) return {};

        queue<TreeNode*> q;
        vector<vector<int>> ans;

        q.push(root);

        while(!q.empty()){
            int sz = q.size();
            vector<int> level;

            for(int i=0; i<sz; i++){
                TreeNode* t = q.front();
                q.pop();

                level.push_back(t->val);

                if(t->left) q.push(t->left);
                if(t->right) q.push(t->right);
            }

            ans.push_back(level);
        }

        return ans;
    }
};
