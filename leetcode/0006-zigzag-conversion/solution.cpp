class Solution {
public:
    string convert(string s, int numRows) {
        if (numRows == 1) return s;

        vector<string> d(numRows);

        int r = 0;
        bool down = false;

        for (char c : s) {
            d[r] += c;

            if (r == 0 || r == numRows - 1)
                down = !down;

            r += (down ? 1 : -1);
        }

        string ans;

        for (auto &x : d)
            ans += x;

        return ans;
    }
};
