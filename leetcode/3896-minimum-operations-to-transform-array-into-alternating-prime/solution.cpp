class Solution {
public:
  int minOperations(vector<int>& nums) {
    auto is_pr=[](int x) -> bool {
      if (x <= 1) return false;
      if (x <= 3) return true;
      if (!(x % 2) || !(x % 3)) return false;
      for (int i=5; i * i <= x; i += 6) {
        if (!(x % i) || !(x % (i + 2))) return false;
      }
      return true;
    };
    int ans=0;
    int n=nums.size();
    for (int i=0; i<n; ++i) {
      int val=nums[i];
      if ((i & 1) == 0) {
        if (val<2) {
          ans += (2 - val);
          val=2;
        }
        while (!is_pr(val)) {
          val++;
          ans++;
        }
      } else {
        if (is_pr(val)) {
          ans += (val == 2) ? 2 : 1;
        }
      }
    }
    return ans;
  }
};
