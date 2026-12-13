class Solution {
public:
    bool checkPerfectNumber(int num) {
        int c=1, n=0;
        while(c*c<=num){
            if(num%c==0){
                n+=c;
                if(c!=(num/c)) n+=(num/c);
            }
            c++;
        }
        return n-num==num;
    }
};
