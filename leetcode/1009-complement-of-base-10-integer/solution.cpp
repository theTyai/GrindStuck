class Solution {
public:
    int bitwiseComplement(int n) {
        if(n==0) return 1;
        int a=0,i=0;
        while(n!=0)
        {
            if(!(n&1)) a+=pow(2,i);
            i++;
            n=n>>1;
        }
        return a;
    }
};
