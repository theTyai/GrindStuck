class Solution {
public:
    int func(int x) {
        int mn=9, mx=0;
        while(x>0) {
            int d=x%10;
            mn=min(mn, d);
            mx=max(mx, d);
            x/=10;
        }
        return mx-mn;
    }

    int maxDigitRange(vector<int>& nums) {
        int mx=-1, ans=0;
        for(int x:nums) mx=max(mx, func(x));
        for(int x:nums) if(func(x)==mx) ans+=x;
        return ans;
    }
};
