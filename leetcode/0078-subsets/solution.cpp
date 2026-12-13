class Solution {
        void fnc(int i, vector<int>& nums, vector<int>& t, vector<vector<int>>& ans){
            if(i==nums.size()){ans.push_back(t); return;}
            fnc(i+1, nums, t, ans);
            t.push_back(nums[i]);
            fnc(i+1, nums, t, ans);
            t.pop_back();
        }
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> ans;
        vector<int> t;
        fnc(0, nums, t, ans);
        sort(ans.begin(), ans.end());
        return ans;
    }
};
