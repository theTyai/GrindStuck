class Solution {
public:
    int characterReplacement(string s, int k) {
        vector<int> f(26,0);
        int l=0, r=0, m=INT_MIN, ans=0;
        while(r<s.length())
        {
            f[s[r]-'A']++;
            m=max(m, f[s[r]-'A']);
            while(r-l+1-m>k) f[s[l]-'A']--, l++;
            ans=max(ans, r-l+1);
            r++;
        }
        return ans;
    }
};
