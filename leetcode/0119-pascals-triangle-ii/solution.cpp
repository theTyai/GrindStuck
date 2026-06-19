class Solution {
public:
    vector<int> getRow(int rowIndex) {
        vector<int> ans;
        long long a=1;
        ans.push_back(1);
        for(int c=1; c<=rowIndex; c++){
            a*=(rowIndex-c+1);
            a/=c;
            ans.push_back(a);
        }
        return ans;
    }
};
