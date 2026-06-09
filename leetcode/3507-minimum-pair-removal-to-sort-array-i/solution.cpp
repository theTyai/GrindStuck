class Solution {
public:
    bool isSorted(vector<int> v){
        for(int i=0; i<(int)v.size()-1; i++) 
            if(v[i]>v[i+1]) return false;
        return true;
    }

    int minimumPairRemoval(vector<int>& nums) {
        int a=0, n=nums.size();

        while(!isSorted(nums))
        {
            a++;
            int s=INT_MAX, p=1;

            for(int i=1; i<n; i++) 
                if(nums[i-1]+nums[i]<s) {
                    s=nums[i-1]+nums[i];
                    p=i;
                }

            nums[p-1]=s;

            for(int i=p; i<n-1; i++) 
                nums[i]=nums[i+1];

            n--;
            nums.pop_back();
        }       

        return a; 
    }
};
