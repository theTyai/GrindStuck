class Solution {
public:
  long long maxProduct(vector<int>& nums) {
    sort(nums.begin(),nums.end());
    int n=nums.size();
    long long a=nums[0],b=nums[1], x=nums[n-1],y=nums[n-2];
    return max({1LL*100000*x*y, -1LL*100000*a*x, 1LL*100000*a*b, -1LL*100000*x*y});
  }
};