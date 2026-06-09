class Solution {
public:
    int earliestFinishTime(vector<int>& landStartTime, vector<int>& landDuration, vector<int>& waterStartTime, vector<int>& waterDuration) {
        int ans=INT_MAX,n=landStartTime.size(), m=waterStartTime.size();
        for (int i=0; i<n; i++) {
            int ld=landStartTime[i]+landDuration[i];
            for (int j=0; j<m; j++) {
                ans=min(ans, max(ld, waterStartTime[j])+waterDuration[j]);
                int wd=waterStartTime[j]+waterDuration[j];
                ans=min(ans, max(wd, landStartTime[i])+landDuration[i]);
            }
        }
        return ans;
    }
};
