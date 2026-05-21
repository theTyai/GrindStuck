class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int m=INT_MAX, p=INT_MIN;
        for(int x:prices)
        {
            if(x<m) m=x;
            p=max(p, x-m);
        }
        return p;
    }
};
