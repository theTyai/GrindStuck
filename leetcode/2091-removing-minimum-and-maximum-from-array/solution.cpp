class Solution {
public:
    int minimumDeletions(vector<int>& nums) {
        int mnIdx=0,mxIdx=0,n = nums.size();
        for(int i=0; i<n; i++) {
            if(nums[i]<nums[mnIdx]) mnIdx=i;
            if(nums[i]>nums[mxIdx]) mxIdx=i;
        }
        int i=min(mnIdx, mxIdx), j=max(mnIdx, mxIdx);
        return min({j+1, n-i, (i+1)+(n-j)});
    }
};
