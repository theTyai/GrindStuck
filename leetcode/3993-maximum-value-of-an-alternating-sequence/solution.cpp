class Solution {
public:
    long long maximumValue(int n, int s, int m) {
        if(n==1) return s;
        long long a=n, b=m, ans=s+(a/2)*b;
        ans=ans-(a/2 -1);
        return ans;
    }
};
