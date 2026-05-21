class Solution {
public:
    vector<int> intersect(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<int,int> mp1,mp2;
        vector<int> ans;
        for(int x:nums1) mp1[x]++;
        for(int x:nums2) mp2[x]++;
        for(auto &p:mp1) 
        {
            int c=min(p.second, mp2[p.first]);
            while(c--) ans.push_back(p.first);
        }
        return ans;
    }
};
