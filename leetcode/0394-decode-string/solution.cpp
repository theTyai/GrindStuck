
class Solution {
public:
    string decodeString(string s) {
        string ans="";
        stack<int> nst;
        stack<string> str;
        int num=0;
        for (char c:s) {
            if (isdigit(c)) num=num*10+(c-'0');
            else if(c=='['){
                nst.push(num);
                str.push(ans);
                num=0;
                ans="";
            }
            else if(c==']'){
                int n=nst.top();
                nst.pop();
                string t=str.top();
                str.pop();
                for (int i=0; i<n; i++) t+=ans;
                ans=t;
            }
            else ans+=c;
        }

        return ans;
    }
};
