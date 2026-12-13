class Solution {
public:
  int ans=0;
  void solve(vector<int>& nums,int l,int r,long long pr,int k) {
    if(r==nums.size() || pr>=k) return;
    pr*=nums[r];
    if(pr<k) ans++;
    else return;
    solve(nums,l,r+1,pr,k);
  }
  int numSubarrayProductLessThanK(vector<int>& nums,int k) {
    ans=0;
    int n=nums.size();
    for(int i=0;i<n;i++) solve(nums,i,i,1,k);
    return ans;
  }
};
