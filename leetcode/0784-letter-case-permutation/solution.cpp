class Solution {
    void func(int i, string t, string s, vector<string>& ans){
        while(i>=0 && isdigit(s[i])) {t=s[i]+t,i--;}
        if(i<0){ans.push_back(t); return;}
        t=s[i]+t;
        t[0]=tolower(s[i]);
        func(i-1, t, s, ans);
        t[0]=toupper(s[i]);
        func(i-1, t, s, ans);
    }
public:
    vector<string> letterCasePermutation(string s) {
        vector<string> ans;
        string t="";
        int n=s.length();
        func(n-1, t, s, ans);
        return ans;
    }
};
