class Solution {
public:
    string processStr(string s) {
        string a="";
        for(char c:s){
            if(isalnum(c)) a+=c;
            else if(c=='*') {if(!a.empty()) a.pop_back();}
            else if(c=='#') a+=a;
            else if(c=='%') reverse(a.begin(), a.end());
        }
        return a;
    }
};
