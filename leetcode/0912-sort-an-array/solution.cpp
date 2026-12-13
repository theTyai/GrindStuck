class Solution {
    void merge(vector<int>& nums, int l, int m, int r){
        vector<int> t;
        int i=l, j=m+1;
        while(i<=m && j<=r){
            if(nums[i]<=nums[j]) t.push_back(nums[i++]);
            else t.push_back(nums[j++]);
        }
        while(i<=m) t.push_back(nums[i++]);
        while(j<=r) t.push_back(nums[j++]);
        for(int k=0; k<t.size(); k++) nums[k+l]=t[k];
    }

    void help(vector<int>& nums, int l, int r){
        if(l>=r) return;
        int m=(l+r)/2;
        help(nums, l, m);
        help(nums, m+1, r);
        merge(nums, l, m, r);
    }
public:
    vector<int> sortArray(vector<int>& nums) {
        help(nums, 0, nums.size()-1);
        return nums;
    }
};
