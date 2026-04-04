class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int m=INT_MIN,s=0;
        for(int x:nums)
        {
            s+=x;
            if(s>m) m=s;
            if(s<0) s=0;
        }
        return m;
    }
};
