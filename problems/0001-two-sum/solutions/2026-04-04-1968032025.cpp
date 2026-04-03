class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        for(int i=0; i<nums.size(); i++)
        {
            int t=target-nums[i];
            for(int j=0; j<nums.size(); j++) if(i!=j && nums[j]==t) return {i,j};
        }
        return {};
    }
};
