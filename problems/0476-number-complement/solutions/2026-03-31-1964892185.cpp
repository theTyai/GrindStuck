class Solution {
public:
    int findComplement(int num) {
        int a=0,i=0;
        while(num!=0)
        {
            if(!(num&1)) a+=pow(2,i);
            i++;
            num=num>>1;
        }
        return a;
    }
};
