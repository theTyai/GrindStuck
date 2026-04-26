class Solution{
  public:
    long long minOperations(vector<int>& nums){
        int n=nums.size(); 
        long long t=0;
        for(int i=0;i<n-1;i++) if(nums[i]>nums[i+1]) t+=(long long)nums[i]-nums[i+1];
        return t;
    }
};
