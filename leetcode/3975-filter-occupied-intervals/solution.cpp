class Solution {
public:
    vector<vector<int>> filterOccupiedIntervals(vector<vector<int>>& occupiedIntervals, int freeStart, int freeEnd) {
        sort(occupiedIntervals.begin(), occupiedIntervals.end());
        vector<vector<int>> m, ans; 

        for (auto& p:occupiedIntervals) {
            if (m.empty() || p[0]>m.back()[1]+1) m.push_back(p);
            else m.back()[1]=max(m.back()[1], p[1]);
        }
        for (auto& i : m) {
            int s=i[0], e=i[1];
            if(s>=freeStart && e<=freeEnd) continue;
            if (e<freeStart || s>freeEnd) ans.push_back({s, e});
            else {
                if(s<freeStart) ans.push_back({s, freeStart-1});
                if(e>freeEnd) ans.push_back({freeEnd+1, e});
            }
        }
        return ans;
        
    }
};
