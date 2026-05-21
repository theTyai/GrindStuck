class Solution {
public:
    bool isPerfectSquare(int num) {
        if(num==1||num==0) return true;
        int l=0, h=num/2;
        while(l<=h)
        {
            int m=(l+h)/2;
            long long sq=1LL*m*m;
            if(sq==num) return true;
            else if(sq<num) l=m+1;
            else h=m-1;
        }
        return false;
    }
};
