class Solution {
public:
    vector<int> decrypt(vector<int>& code, int k) {
        int n = code.size();
        vector<int> ans(n, 0);

        if (k == 0) return ans;

        if (k > 0) {
            int window = 0;

            // initial window sum
            for (int i = 1; i <= k; i++) {
                window += code[i % n];
            }

            for (int i = 0; i < n; i++) {
                ans[i] = window;
                window -= code[(i + 1) % n];
                window += code[(i + k + 1) % n];
            }
        } 
        else {
            int kk = -k;
            int window = 0;

            // previous kk elements
            for (int i = 1; i <= kk; i++) {
                window += code[(n - i) % n];
            }

            for (int i = 0; i < n; i++) {
                ans[i] = window;
                window -= code[(i - kk + n) % n];
                window += code[i];
            }
        }

        return ans;
    }
};
