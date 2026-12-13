class Solution {
public:
    int candyDistribution(int numAdults, int numChildren){
        int t=0;
        while(numChildren>=0){
            if(numAdults>=4 && numChildren>=8) numAdults-=4, numChildren-=8, t+=5;
            else if(numAdults<4 && numChildren>=12-numAdults) numChildren-=(4-numAdults+8), numAdults=0, t+=5;
            else break;
        }
        return t;
    }
};
