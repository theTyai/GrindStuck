class Solution {
public:
  vector<int> findValidElements(vector<int>& nums) {
    int n = nums.size();
    vector<int> res, l(n), r(n);

    l[0] = -1;
    for (int i = 1; i < n; i++) l[i] = max(l[i - 1], nums[i - 1]);

    r[n - 1] = -1;
    for (int i = n - 2; i >= 0; i--) r[i] = max(r[i + 1], nums[i + 1]);

    for (int i = 0; i < n; i++) if (i == 0 || i == n - 1 || nums[i] > l[i] || nums[i] > r[i]) res.push_back(nums[i]);
    return res;
  }
};
