class Solution {
public:
    long long maxValidPairSum(vector<int>& nums, int k) {
        int n=nums.size();
        long long ans=0;
        long long best=nums[0];
        for (int j=k; j<n; j++) {
            best=max(best, (long long)nums[j-k]);
            ans=max(ans, best+nums[j]);
        }

        return ans;
    }
};
