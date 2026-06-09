class Solution {
public:
    int sumOfGoodIntegers(int n, int k) {
        int s=0, l=max(1, n-k), u=n+k;
        for(int x=l; x<=u; ++x) if((n&x)==0) s+=x;        
        return s;
    }
};
