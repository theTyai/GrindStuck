class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        vector<vector<int>> ans;
        for(int r=0; r<numRows; r++){
            vector<int> t;
            long long a=1;
            t.push_back(a);
            for(int c=1; c<=r; c++){
                a=a*(r-c+1);
                a/=c;
                t.push_back(a);
            }
            ans.push_back(t);
        }
        return ans;
    }
};
