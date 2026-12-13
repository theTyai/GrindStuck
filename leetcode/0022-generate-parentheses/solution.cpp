class Solution {
public:
    void f(int o, int c, int n, string s, vector<string>& ans){
        if(o==c && (o+c)==2*n){
            ans.push_back(s);
            return;
        }
        if(o<n) f(o+1, c, n, s+'(', ans);
        if(o>c) f(o, c+1, n, s+')', ans);
    }
    vector<string> generateParenthesis(int n) {
        vector<string> ans;
        f(0, 0, n, "", ans);
        return ans;
    }
};
