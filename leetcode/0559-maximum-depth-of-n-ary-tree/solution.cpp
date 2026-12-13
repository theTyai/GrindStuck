/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> children;

    Node() {}

    Node(int _val) {
        val = _val;
    }

    Node(int _val, vector<Node*> _children) {
        val = _val;
        children = _children;
    }
};
*/

class Solution {
public:
    int maxDepth(Node* root) {
        if(root==nullptr) return 0;
        if(root->children.size()==0) return 1;
        int mx=0;
        queue<Node*>q;
        q.push(root);
        while(q.size()>0){
        int n = q.size();
        mx++;
        for(int i = 0;i<n;i++){
        Node* temp = q.front();
        q.pop();
        for(auto it:temp->children){
            q.push(it);
        }
        }
        }
        return mx;
    }
};
