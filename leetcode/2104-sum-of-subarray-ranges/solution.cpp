class Solution {
public:
    long long solve(vector<int>& nums, int start, int i, int mn, int mx) {
        int n=nums.size();
        if(i==n) return 0;
        mn=min(mn,nums[i]);
        mx=max(mx,nums[i]);
        return (mx-mn) + solve(nums,start,i+1,mn,mx);
    }

    long long subArrayRanges(vector<int>& nums) {
        long long ans=0;
        int n=nums.size();
        for(int i=0; i<n; i++) ans+=solve(nums,i,i,INT_MAX,INT_MIN);
        return ans;
    }
};
