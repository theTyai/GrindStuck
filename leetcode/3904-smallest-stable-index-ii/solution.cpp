class Solution {
public:
  int firstStableIndex(vector<int>& nums, int k) {
    int n=nums.size();
    vector<int> s(n);
    s[n-1]=nums[n-1];
    for(int i=n-2; i>=0; --i) s[i]=min(nums[i], s[i+1]);
    int m=-1;
    for(int i=0; i<n; ++i) {
      m=max(m, nums[i]);
      if(m-s[i]<=k) return i;
    }
    return -1;
  }
};
