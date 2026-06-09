class Solution {
public:
    int countGoodSubstrings(string s) {
        int l=0, ans=0;
        while(l+2<s.length())
        {
            if(s[l]!=s[l+1]&& s[l+1]!=s[l+2] && s[l]!=s[l+2]) ans++;
            l++;
        }
        return ans;
    }
};
