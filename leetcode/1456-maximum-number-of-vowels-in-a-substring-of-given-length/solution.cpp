class Solution {
public:
    bool is_v(char &c)
    {
        if(c=='a'||c=='e'||c=='i'||c=='o'||c=='u') return true;
        return false;
    }
    int maxVowels(string s, int k) {
        int l=0,r=k-1;
        int c=0,m=0;
        for(int i=l; i<=r; i++) if(is_v(s[i])) c++;
        m=c;
        while(r+1<s.length())
        {
            if(is_v(s[l])) c--;
            l++;
            r++;
            if(is_v(s[r])) c++;
            m=max(c,m);
        }
        return m;
    }
};
