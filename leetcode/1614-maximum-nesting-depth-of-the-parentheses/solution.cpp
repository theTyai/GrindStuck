class Solution {
public:
    int maxDepth(string s) {
        stack<char> st;
        int m=0;
        for(char c:s){
            if(c=='('){
                st.push(c);
                m=max(m, (int)st.size());
            }
            else if(c==')') st.pop();
        }
        return m;
    }
};
