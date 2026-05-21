class Solution {
public:
    int minOperations(vector<int>& nums) {
        unordered_map<int,int> mp;
        for(int x : nums) mp[x]++;
        int c = 0;
        for(auto &p : mp)
        {
            int f = p.second;
            if(f == 1)  return -1;
            if(f % 3 == 0) c += f / 3;
            else if(f % 3 == 1) c += (f - 4) / 3 + 2; 
            else c += f / 3 + 1;
        }
        return c;
    }
};
