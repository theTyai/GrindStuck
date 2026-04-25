class Solution {
public:
    int compareBitonicSums(vector<int>& nums) {
        int n = nums.size(), m=0;
        for(int i=1; i<n; i++) if (nums[i]>nums[m]) m=i;
        long long ls=0, rs=0; 
        for(int i=0; i<=m; i++) ls+=nums[i];    
        for(int i=m; i<n; i++) rs+=nums[i];      
        if(ls>rs) return 0;
        if(rs>ls) return 1;
        return -1;
    }
};
