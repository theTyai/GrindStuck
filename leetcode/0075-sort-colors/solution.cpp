class Solution {
public:
    void sortColors(vector<int>& nums) {
        int c[3]={0};
        for(int x:nums) c[x]++;
        int i=0;
        for(int cl=0; cl<3; cl++) while(c[cl]--) nums[i++]=cl;
    }
};
