class Solution {
public:
    int maxCount(vector<int>& banned, int n, int maxSum) {
        int c=0, sum=0;
        for(int i=1; i<=n; i++) {
            bool found=false;
            for(int j=0; j<banned.size(); j++) {
                if(i==banned[j]) {
                    found=true;
                    break;
                }
            }
            if(!found){
                if(sum+i>maxSum) return c;
                sum+=i;
                c++;
            }
        }
        return c;
    }
};