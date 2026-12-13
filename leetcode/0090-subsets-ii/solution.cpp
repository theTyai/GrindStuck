class Solution {
    void fnc(int i, int n, vector<int>& nums, vector<int>& t, vector<vector<int>>& ans){
        ans.push_back(t);
        for(int j=i; j<n; j++) {
            if(j>i && nums[j]==nums[j-1])            continue;
            t.push_back(nums[j]);
            fnc(j+1, n, nums, t, ans);
            t.pop_back();
        }
    }
public:
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> ans;
        vector<int> t;
        fnc(0, nums.size(), nums, t, ans);
        return ans;
    }
};
