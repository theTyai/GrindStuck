class Solution {
public:
    int waysToSplitArray(vector<int>& nums) {
        long long t=0, c=0;
        for(int x:nums) t+=x;
        int ans=0;
        for(int i=0; i<nums.size()-1; i++){
            c+=nums[i], t-=nums[i];
            if(c>=t) ans++;
        }
        return ans;
    }
};