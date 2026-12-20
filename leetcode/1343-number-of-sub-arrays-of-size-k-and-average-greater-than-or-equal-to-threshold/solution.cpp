class Solution {
public:
    int c=0;

    void solve(vector<int>& arr, int i, int s, int k, int threshold) {
        int n=arr.size();
        if(i==n) return;
        s += arr[i];
        if (i>=k-1) {
            if(s/k>=threshold) c++;
            s-=arr[i-k+1];
        }
        solve(arr, i + 1, s, k, threshold);
    }

    int numOfSubarrays(vector<int>& arr, int k, int threshold) {
        c=0;
        solve(arr, 0, 0, k, threshold);
        return c;
    }
};
