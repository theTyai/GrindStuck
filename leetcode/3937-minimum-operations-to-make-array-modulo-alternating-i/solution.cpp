class Solution {
public:
    int minOperations(vector<int>& nums, int k) {
        int a=INT_MAX, n=nums.size();
        for(int j=0; j<k; ++j){
            for(int y=0; y<k; ++y){
                if(j==y) continue; 
                int c=0; 
                for(int i=0; i<n; ++i){
                    int r=nums[i]%k, t=(i%2==0)?j:y;
                    c+=min((t-r+k)%k,(r-t+k)%k);
                }
                a=min(a, c);
            }
        }
        return a;
    }
};
