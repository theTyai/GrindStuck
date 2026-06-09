class Solution {
public:
    vector<int> findAnagrams(string s, string p) {

        vector<int> ans;

        unordered_map<char, int> mp, d;

        for(char c : p)
            mp[c]++;

        int l = 0, r = 0;

        while(r < s.length())
        {
            d[s[r]]++;

            // maintain window size
            if(r - l + 1 > p.length())
            {
                d[s[l]]--;

                if(d[s[l]] == 0)
                    d.erase(s[l]);

                l++;
            }

            // compare maps
            if(r - l + 1 == p.length() && d == mp)
            {
                ans.push_back(l);
            }

            r++;
        }

        return ans;
    }
};
