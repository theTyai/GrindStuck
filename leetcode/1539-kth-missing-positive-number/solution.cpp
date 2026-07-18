class Solution {
public:
    int findKthPositive(vector<int>& arr, int k) {
        unordered_set<int> st(arr.begin(), arr.end());
        vector<int> d;
        for(int i=1; i<=arr.back()+k; i++) if(!st.count(i)) d.push_back(i);
        return d[k-1];
    }
};
