
class Solution {
    void func(int i, int s, vector<int>& nums, vector<int>& t, vector<vector<int>>& ans, int target) {
        if(s==target) {
            ans.push_back(t);
            return;
        }
        if(i==nums.size() || s>target) return;
        t.push_back(nums[i]);
        func(i+1, s+nums[i], nums, t, ans, target);
        t.pop_back();

        while(i+1<nums.size() && nums[i]==nums[i+1]) i++;

        func(i+1, s, nums, t, ans, target);
    }

public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());

        vector<vector<int>> ans;
        vector<int> t;

        func(0, 0, candidates, t, ans, target);

        return ans;
    }
};
