class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        if(nums.size()==1) return nums[0];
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
