class Solution {
public:
    string fnc(string& t, int n){
        n%=26;
        for(char& c:t){
            if(c-'a'<n) c+=26;
            c-=n;
        }
        return t;
    }
    
    string decryptMessage(string s) {
        string a="", t="";
        int n=0;
        for(char c:s){
            if(isdigit(c)) n=n*10+(c-'0');
            else if(c!='#' && c!=' ') t+=c;
            else if(c=='#') continue;
            else a+=fnc(t,n)+' ', t="", n=0;
        }
        if(!t.empty()) a+=fnc(t,n);
        return a;
    }
};
