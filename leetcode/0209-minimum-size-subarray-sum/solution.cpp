class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
        int l=0, r=0, m=INT_MAX, s=0, n=nums.size();
        while(r<n){
            s+=nums[r];
            while(s>=target) m=min(m,r-l+1), s-=nums[l], l++;
            r++;
        }
        return m==INT_MAX?0:m;
    }
};
