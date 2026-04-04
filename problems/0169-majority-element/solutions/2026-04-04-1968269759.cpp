class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int c=0,el;
        for(int x:nums)
        {
            if(c==0) {el=x; c++;}
            else if(x==el) c++;
            else c--;
        }
        int p=0;
        for(int x:nums) if(x==el) p++;
        if(p>nums.size()/2) return el;
        return -1;
    }
};
