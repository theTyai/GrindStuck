class Solution {
public:
    int minCostClimbingStairs(vector<int>& cost) {
        int n=cost.size();
        vector<int> d(n);
        d[0]=cost[0], d[1]=cost[1];
        for(int i=2; i<n; i++) d[i]=min(d[i-1], d[i-2])+cost[i];
        return min(d[n-1], d[n-2]);
    }
};