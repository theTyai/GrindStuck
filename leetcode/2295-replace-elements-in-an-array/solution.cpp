
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int,int> mp;
        for(int i=0; i<nums.size(); i++) mp[nums[i]]=i;
        for(auto &p:operations){
            int idx=mp[p[0]];
            nums[idx]=p[1];
            mp[p[1]]=idx;
            mp.erase(p[0]);
        }
        return nums;
    }
};
