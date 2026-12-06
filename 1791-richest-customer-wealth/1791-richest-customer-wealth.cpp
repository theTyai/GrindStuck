class Solution {
public:
    int maximumWealth(vector<vector<int>>& accounts) {
        int mx=INT_MIN;
        for(auto v:accounts){
            int s=0;
            for(int x:v) s+=x;
            mx=max(s,mx);
        }
        return mx;
    }
};