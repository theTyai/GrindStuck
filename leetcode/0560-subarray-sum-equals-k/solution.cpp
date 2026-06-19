class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<int,int> mp;
        mp[0]=1;
        int p=0, c=0;
        for(int x:nums) {
            p+=x;
            if(mp.count(p-k)) c+=mp[p-k];
            mp[p]++;
        }
        return c;
    }
};
