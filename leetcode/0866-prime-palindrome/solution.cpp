class Solution {
private:
    bool isPrime(int val)
    {
        if(val==2||val==3) return true;
        if(val<2 || val%2==0 || val%3==0) return false;
        
        for(int i=5; i*i<=val; i+=6) if(val%i==0 || val%(i+2)==0) return false;
        return true;
    }
    bool palindrome(int val)
    {
        int n=val, r=0;
        while(n!=0)
        {
            r=r*10+n%10;
            n/=10;
        }
        return val==r;
    }
public:
    int primePalindrome(int n) {
        
        for(int i=n; i<INT_MAX; i++) {
            if (i>10000000 && i<100000000) {
                i=100000001;
                continue;
            }
            if(palindrome(i)&&isPrime(i)) return i;}
        return -1;
    }
};
