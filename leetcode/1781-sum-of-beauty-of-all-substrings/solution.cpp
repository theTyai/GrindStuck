class Solution {
public:
    int beautySum(string s) {
        int n=s.length(), a=0;
        for(int i=0; i<n; i++){
            unordered_map<char, int> mp;
            for(int j=i; j<n; j++){
                mp[s[j]]++;
                int mn=INT_MAX, mx=INT_MIN;
                for(auto p:mp) mx=max(mx, p.second), mn=min(mn, p.second);
                a+=abs(mx-mn);
            }
        }
        return a;
    }
};
