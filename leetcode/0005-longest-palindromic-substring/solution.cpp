class Solution {
public:
    string longestPalindrome(string s) {
        int l=0, r=1, n=s.length();
        string ans=s.substr(0,1);
        while(r<n)
        {
            int a=l,b=r;
            bool p=true;
            while(a<=b)
            {
                if(s[a]!=s[b])
                {
                    p=false;
                    break;
                }
                a++;
                b--;
            }
            if(p && r-l+1>ans.length()) ans=s.substr(l,r-l+1);
            l++;
            if(l==r)
            {
                l=0;
                r++;
            }
        }
        return ans;
    }
};
