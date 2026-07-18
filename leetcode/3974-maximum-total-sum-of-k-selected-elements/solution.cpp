class Solution {
public:
    long long maxSum(vector<int>& nums, int k, int mul) {
        sort(nums.begin(), nums.end());
        int n=nums.size();
        long long s=0;
        int c=mul;
        for (int i=0; i<k; ++i) {
            long long v=nums[n-1-i];
            if (c>1){
                s+=(long long)v*c;
                c--;
            } else s+=v;
        }
        
        return s;
    }
};
