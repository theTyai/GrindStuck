class Solution {
public:
    bool validDigit(int n, int x) {
        string s=to_string(n);
        char t=x+'0';
        if (s[0]==t) return false;
        int c=0;
        for (char a:s) if (a==t)  c++;
        return c>=1;
    }
};
