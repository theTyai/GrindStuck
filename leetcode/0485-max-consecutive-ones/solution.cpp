class Solution {
public:
    int findMaxConsecutiveOnes(vector<int>& nums) {
        int i=0, m=0,mx=0;
        while(i<nums.size())
        {
            if(nums[i]==1) m++,mx=max(m,mx);
            else m=0;
            i++;
        }
        return mx;
    }
};
