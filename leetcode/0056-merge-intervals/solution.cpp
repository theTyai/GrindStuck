class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end());
        vector<vector<int>> ans;
        int l=0, n=intervals.size();
        while(l<n){
            int i=intervals[l][0], j=intervals[l][1], r=l+1;

            while(r<n && intervals[r][0]<=j) {
                j=max(j, intervals[r][1]), r++;
            }
            ans.push_back({i, j});
            l=r;
        }
        return ans;
    }
};
