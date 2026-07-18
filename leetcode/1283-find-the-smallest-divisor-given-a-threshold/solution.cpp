class Solution {
public:
    bool f(vector<int>& arr, int d, int t){
        int s=0;
        for(int x:arr) s+=(x+d-1)/d;
        return s<=t;
    }
    int smallestDivisor(vector<int>& nums, int threshold) {
        int l=1, r=*max_element(nums.begin(), nums.end()), a=0;
        while(l<=r){
            int m=(l+r)/2;
            if(m==0) {l=1; continue;}
            if(f(nums, m, threshold)) a=m, r=m-1;
            else l=m+1;
        }
        return a;
    }
};
