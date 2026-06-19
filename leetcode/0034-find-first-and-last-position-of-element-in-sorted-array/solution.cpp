class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        vector<int> s;
        for(int i=0; i<nums.size(); i++)
            if(nums[i]==target) s.push_back(i);
        if(s.empty()) return {-1,-1};
        return {s[0], s.back()};
    }
};
