class Solution {
public:
    vector<string> generateValidStrings(int n, int k) {
        vector<string> r;
        f(0, 0, 0, "", r, n, k);
        return r;
    }
    void f(int i, int c, int p, string s, vector<string>& r, int n, int k) {
        if(i==n) {r.push_back(s); return;}
        f(i+1, c, 0, s+'0', r, n, k);
        if(!p&& c+i<=k) f(i+1, c+i, 1, s+'1', r, n, k);
    }
};
