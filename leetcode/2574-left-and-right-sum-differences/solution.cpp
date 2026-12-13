class Solution {
public:
    vector<int> leftRightDifference(vector<int>& nums) {
        long long c=0, t=0;
        vector<int> ans(nums.size());
        for(int x:nums) t+=x;
        for(int i=0; i<nums.size(); i++){
            t-=nums[i];
            ans[i]=abs(t-c);
            c+=nums[i];
        }
        return ans;
    }
};
