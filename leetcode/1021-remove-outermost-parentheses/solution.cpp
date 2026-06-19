class Solution {
public:
    string removeOuterParentheses(string s) {
        string ans;
        int o=0;
        for(char c:s) {
            if(c=='(') {
                if(o>0) ans+=c;
                o++;
            }else{
                o--;
                if(o>0) ans+=c;
            }
        }
        return ans;
    }
};
