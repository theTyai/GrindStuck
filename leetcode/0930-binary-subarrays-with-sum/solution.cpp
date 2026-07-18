class Solution {
public:
    int numSubarraysWithSum(vector<int>& nums, int goal) {
        return atMost(nums, goal)-atMost(nums, goal-1);
    }

private:
    int atMost(vector<int>& nums, int goal) {
        if (goal<0) return 0;
        int i=0, s=0, c=0;
        for (int j=0; j<nums.size(); j++) {
            s+=nums[j];
            while(s>goal) s-=nums[i], i++;
            c+=(j-i+1);
        }
        return c;
    }
};
