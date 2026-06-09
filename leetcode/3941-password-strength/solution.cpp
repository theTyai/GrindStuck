class Solution {
public:
    int passwordStrength(string password) {
        unordered_map<char, int> mp;
        for (char c:password) mp[c]++;
        int ans=0;
        for (auto &p:mp) {
            if (islower(p.first)) ans+=1;
            else if (isupper(p.first)) ans+=2;
            else if (isdigit(p.first)) ans+=3;
            else if (p.first=='!' || p.first=='@' || p.first=='#' || p.first=='$') ans+=5;
        }
        return ans;
    }
};
