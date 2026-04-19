class Solution {
public:
  int firstStableIndex(vector<int>& nums, int k) {
    int s=nums.size();
    vector<int> mn(s);
    mn[s-1]=nums[s-1];
    for(int i=s-2; i>=0; --i) mn[i]=min(nums[i], mn[i+1]);
    int mx=-1;
    for(int i=0; i<s; ++i) {
      mx=max(mx, nums[i]);
      if(mx-mn[i]<=k) return i;
    }
    return -1;
  }
};
