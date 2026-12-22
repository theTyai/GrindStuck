bool solve(vector<int>& nums, int n, int k, int i) {
  if(k==0) return true;
  if(i==n || k<0) return false;
  return solve(nums, n, k-nums[i], i+1) || solve(nums, n, k, i+1);
}

bool existsSubsequence(vector<int>& nums, int n, int k) {
  return solve(nums, n, k, 0);
}
