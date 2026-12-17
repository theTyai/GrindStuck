class Solution {
public:
  long long minimalKSum(vector<int>& nums, int k) {
    sort(nums.begin(), nums.end());
    long long s=0, p=0;
    for(int x:nums) {
      if(x<=p) continue;
      long long t=min((long long)k, x-p-1);
      s+=(p+1+p+t)*t/2;
      k-=t;
      p=x;
      if(k==0) return s;
    }
    return s+(p+1+p+k)*k/2;
  }
};