class Solution {
public:
    vector<vector<int>> findDifference(vector<int>& nums1, vector<int>& nums2) {
        unordered_set<int> n1(nums1.begin(), nums1.end()), n2(nums2.begin(), nums2.end());
        vector<int> f,s;
        for(int x:n1) if(!n2.count(x)) f.push_back(x);
        for(int x:n2) if(!n1.count(x)) s.push_back(x);
        return {f,s};
    }
};
