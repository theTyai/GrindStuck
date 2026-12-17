class Solution {
public:
    int findMiddleIndex(vector<int>& nums) {
        long long c=0, t=0;
        for(int x:nums) t+=x;
        for(int i=0; i<nums.size(); i++){
            t-=nums[i];
            if(t==c) return i;
            c+=nums[i];
        }
        return -1;
    }
};