class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        long long t=0, c=0;
        int n=nums.size();
        for(int x:nums) t+=x;

        long long mn=LLONG_MAX;
        int ans=0;

        for(int i=0; i<nums.size(); i++){
            c+=nums[i], t-=nums[i];
            long long l=c/(i+1), r=(i==n-1)?0:t/(n-i-1);
            long long d=abs(l-r);
            if(d<mn) mn=d, ans=i;
        }
        return ans;
    }
};