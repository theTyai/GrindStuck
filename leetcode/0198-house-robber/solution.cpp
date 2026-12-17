class Solution {
public:
    int rob(vector<int>& nums) {
        if(nums.size()==1) return nums[0];
        int n=nums.size(), p1=nums[0], p2=max(nums[0], nums[1]);
        for(int i=2; i<n; i++){
            int c=max(nums[i]+p1, p2);
            p1=p2;
            p2=c;
        }
        return p2;
    }
};