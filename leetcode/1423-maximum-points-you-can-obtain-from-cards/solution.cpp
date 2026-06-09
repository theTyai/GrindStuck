class Solution {
public:
    int maxScore(vector<int>& cardPoints, int k) {

        int n = cardPoints.size(), total = 0;
        for(int x : cardPoints) total += x;

        int window = n - k, l = 0, s = 0;

        for(int i = 0; i < window; i++) s += cardPoints[i];

        int m = s;

        for(int r = window; r < n; r++) {
            s += cardPoints[r];
            s -= cardPoints[l++];
            m = min(m, s);
        }

        return total - m;
    }
};
