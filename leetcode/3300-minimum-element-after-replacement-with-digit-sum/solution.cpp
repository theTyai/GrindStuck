class Solution {
public:
    int sum(int n)
    {
        int s=0;
        while(n!=0)
        {
            s+=n%10;
            n/=10;
        }
        return s;
    }
    int minElement(vector<int>& nums) {
        int m=INT_MAX;
        for(int x:nums) m=min(m,sum(x));
        return m;
    }
};
