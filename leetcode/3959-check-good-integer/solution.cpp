class Solution {
public:
    bool checkGoodInteger(int n) {
        int d=0, s=0, t=n;
        while(t>0) {
            d+=t%10;
            s+=((t%10)*(t%10));
            t/=10;
        }
        return (s-d)>=50;
    }
};
