class Solution {
public:
    int findMin(vector<int>& nums) {
        int m=INT_MAX;
        for(int x:nums) m=min(m,x);
        return m;
    }
};
