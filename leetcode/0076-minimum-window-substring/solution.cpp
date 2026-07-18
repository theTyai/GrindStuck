class Solution {
public:
    string minWindow(string s, string t) {
        if (s.size() < t.size()) return "";

        vector<int> c(128);
        for (char x : t) c[x]++;

        int l = 0, r = 0, req = t.size(), st = 0, mn = INT_MAX;

        while (r < s.size()) {
            if (c[s[r]]-- > 0) req--;
            r++;

            while (!req) {
                if (r - l < mn) mn = r - l, st = l;
                if (++c[s[l++]] > 0) req++;
            }
        }

        return mn == INT_MAX ? "" : s.substr(st, mn);
    }
};
