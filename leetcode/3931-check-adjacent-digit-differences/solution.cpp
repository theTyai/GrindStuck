class Solution {
public:
    bool isAdjacentDiffAtMostTwo(string s) {
        int a=s[0];
        for(int i=1; i<s.length(); i++) if(abs((s[i]-'0')-(s[i-1]-'0'))>2) return false;
        return true;
    }
};
