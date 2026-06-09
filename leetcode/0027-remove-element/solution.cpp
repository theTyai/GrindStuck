class Solution {
public:
    int removeElement(vector<int>& nums, int val) {
        int i=0, n=nums.size();
        while(i<n && nums[i]!=val) i++;
        int j=i+1;
        while(j<n)
        {
            if(nums[j]!=val) swap(nums[i++], nums[j]);
            j++;
        }
        return i;
    }
};
