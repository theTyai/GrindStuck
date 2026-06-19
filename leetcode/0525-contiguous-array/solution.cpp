class Solution {
public:
    int findMaxLength(vector<int>& nums) {
        int s=0, m=0, n=nums.size();
        unordered_map<int, int> mp;
        mp[0]=-1;
        for(int i=0; i<n; i++){
            if(nums[i]==0) s+=-1; 
            else s++;; 
            if(mp.count(s)) m=max(m, i-mp[s]);
            else mp[s]=i;
        }
        return m;
    }
};
