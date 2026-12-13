class Solution {
public:
    string shiftingLetters(string s, vector<int>&a){
        int n=0;
        for(int i=s.size()-1;i>=0;i--){
            n=(n+a[i])%26;
            s[i]='a'+(s[i]-'a'+n)%26;
        }
        return s;
    }
};