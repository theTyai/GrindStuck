
class Solution {
    bool check(char a,char b,unordered_map<char,unordered_set<char>>&mp){
        if(a==b) return true;
        return mp[a].count(b)>0;
    }

    bool solve(int st,string &s,string &sub,unordered_map<char,unordered_set<char>>&mp){
        int n=sub.size();
        if(st+n>s.size()) return false;
        for(int i=0;i<n;i++) if(!check(sub[i],s[st+i],mp)) return solve(st+1,s,sub,mp);
        return true;
    }

public:
    bool matchReplacement(string s,string sub,vector<vector<char>>& mappings) {
        unordered_map<char,unordered_set<char>> mp;
        for(auto &x:mappings) mp[x[0]].insert(x[1]);
        return solve(0,s,sub,mp);
    }
};
