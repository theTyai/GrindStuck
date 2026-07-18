class Solution {
public:
    bool isMiddleElementUnique(vector<int>& nums) {
        int m=nums.size()/2, x=nums[m], cnt = 0;
        for (int num:nums) if(num==x) cnt++;
        return cnt==1;
    }
};
