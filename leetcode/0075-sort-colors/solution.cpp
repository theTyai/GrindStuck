class Solution {
public:
    void sortColors(vector<int>& nums) {
        int z=0,o=0,d=0;
        for(int x:nums) if(x==0) z++; else if(x==1) o++; else d++;
        int i=0;
        while(z--) nums[i++]=0;
        while(o--) nums[i++]=1;
        while(d--) nums[i++]=2;
    }
};
