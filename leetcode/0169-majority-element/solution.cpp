class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int c1=0,el;
        for(int x:nums)
        {
            if(c1==0) c1++,el=x;
            else if(x==el) c1++;
            else c1--;
        }
        int c2=0;
        for(int x:nums) if(x==el) c2++;
        return (c2>nums.size()/2?el:-1);
    }
};
