class Solution {
public:
    int averageValue(vector<int>& nums) {
        int s=0,c=0;
        for(int x:nums) if(x%6==0) c++, s+=x;
        return (c==0?0:s/c);
    }
};
