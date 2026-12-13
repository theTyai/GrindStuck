class Solution {
    void func(int i, int s, vector<int>& nums, vector<int>& t, vector<vector<int>>& ans, int target){
        if(s==target) {ans.push_back(t); return;}
        if(i==nums.size() || s>target) return;
        func(i+1, s, nums, t, ans, target);
        t.push_back(nums[i]);
        func(i, s+nums[i], nums, t, ans, target);
        t.pop_back();
    }
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        vector<vector<int>> ans;
        vector<int> t;
        func(0, 0, candidates, t, ans, target);
        return ans;
    }
};
