class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int i=0,j=1,c=0;
        while(i<nums.size() &&j<nums.size())
        {
            if(nums[i]!=nums[j]) {nums[++i]=nums[j++];c++;}
            else j++;
        }
        return c+1;
    }
};
