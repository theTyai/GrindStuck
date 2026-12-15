class Solution {
public:
    int fnc(int l, int r, vector<int>& nums){
        int n=r-l+1;
        if(n==1) return nums[l];
        vector<int> d(n,0);
        d[0]=nums[l], d[1]=max(nums[l+1], nums[l]);
        for(int i=2; i<n; i++){
            int c=nums[l+i]+d[i-2];
            d[i]=max(c, d[i-1]);
        }
        return d[n-1];
    }
    int rob(vector<int>& nums) {
        int n=nums.size();
        if(n==1) return nums[0];
        return max(fnc(0, n-2, nums), fnc(1, n-1, nums));
    }
};
