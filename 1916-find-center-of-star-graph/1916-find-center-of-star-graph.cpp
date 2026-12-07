class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        unordered_map<int, int> deg;
        for(auto& p:edges){
            int u=p[0], v=p[1];
            deg[u]++, deg[v]++;
        }
        int m, mx=INT_MIN;
        for(auto& p:deg){
            if(p.second>mx){
                mx=p.second;
                m=p.first;
            }
        }
        return m;
    }
};