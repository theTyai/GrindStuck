class Solution {
public:
    bool isPowerOfFour(int n) {
        if(n==1) return true;
        int i=1;
        while(pow(4,i)<=n)
        {
            if(pow(4,i)==n) return true;
            i++;
        }
        return false;
    }
};
