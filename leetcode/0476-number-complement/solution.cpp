class Solution {
public:
    int findComplement(int num) {
        int a=0,i=0;
        while(num!=0)
        {
            if(!(num&1)) a+=(1<<i);
            i++;
            num=num>>1;
        }
        return a;
    }
};
