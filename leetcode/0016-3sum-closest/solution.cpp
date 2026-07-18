class Solution {
public:
    int threeSumClosest(vector<int>& n, int t) {
        sort(n.begin(), n.end());
        int s=n.size(), r=n[0]+n[1]+n[2];
        for(int i=0; i<s - 2; ++i) {
            int l = i + 1, k = s - 1;
            while (l < k) {
                int c = n[i] + n[l] + n[k];
                if (abs(t - c) < abs(t - r)) r = c;
                if (c < t) ++l;
                else if (c > t) --k;
                else return c;
            }
        }
        return r;
    }
};
