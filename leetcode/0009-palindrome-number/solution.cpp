class Solution {
public:
    bool isPalindrome(int x) {
        if(x<0) return false;
        long long i=0,n=x;
        while(x!=0) i=i*10+(x%10), x/=10;
        return n==i;        
    }
};
