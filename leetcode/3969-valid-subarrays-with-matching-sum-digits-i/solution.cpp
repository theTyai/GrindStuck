class Solution {
public:
    bool d(long long v, int x) {
        int l=v%10;
        while(v>=10) v/=10;
        return v==x && l==x;
    }

    int countValidSubarrays(vector<int>& nums, int x) {
        int n=nums.size(), ans=0;
        for(int i=0; i<n; i++) {
            long long sum=0;
            for(int j=i; j<n; j++) {
                sum+=nums[j];
                ans+=d(sum, x);
            }
        }
        return ans;
    }
};
