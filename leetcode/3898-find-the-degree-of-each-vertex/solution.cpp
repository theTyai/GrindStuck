class Solution {
public:
    vector<int> findDegrees(vector<vector<int>>& matrix) {
        vector<int> ans;
        for(auto &r:matrix)
            {
                int s=0;
                for(int x:r)
                    {
                        s+=x;
                    }
                ans.push_back(s);
            }
        
        return ans;
    }
};
