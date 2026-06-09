class Solution {
public:
    bool checkInclusion(string s1, string s2) {
        int l=0,r=0,n2=s2.length(), n1=s1.length();
        unordered_map<char, int> mp, d;
        for(char c:s1) mp[c]++;
        while(r<n2)
        {
            d[s2[r]]++;
            if(r-l+1>n1)
            {
                d[s2[l]]--;
                if(d[s2[l]]==0) d.erase(s2[l]);
                l++;
            }
            if(r-l+1==n1 && d==mp) return true;
            r++;
        }
        return false;
    }
};
