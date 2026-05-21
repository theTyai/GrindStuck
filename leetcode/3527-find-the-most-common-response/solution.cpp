class Solution {
public:
    string findCommonResponse(vector<vector<string>>& responses) {
        unordered_map<string, int> mp;
        for(auto &p:responses) {
            unordered_set<string> st(p.begin(), p.end());
            for(auto &s:st) mp[s]++;
        }
        int mx=0;
        string ans="";
        for (auto &p:mp) {
            if (p.second>mx || (p.second==mx && p.first<ans)) mx=p.second, ans=p.first;
        }
        return ans;
    }
};
