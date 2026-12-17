class Solution {
public:
    vector<int> twoSum(vector<int>& arr, int target) {
        vector<pair<int, int>> d;
        for(int i=0; i<arr.size(); i++) d.push_back({arr[i], i});
        sort(d.begin(), d.end());
        int l=0, r=arr.size()-1;
        while(l<r){
            int s=d[l].first+d[r].first;
            if(s==target) return {d[l].second, d[r].second};
            else if(s<target) l++;
            else r--;
        }
        return {};
    }
};
