class Solution {
public:
    string rearrangeString(string s, char x, char y) {
        unordered_map<char, int> mp;
        for(char c:s) mp[c]++;
        int ny=mp[y], nx=mp[x];
        string t="";
        for(auto p:mp){
            if(p.first!=x && p.first!=y){
                for(int i=0; i<p.second; i++) t+=p.first;
            }
        }
        for(int i=0; i<ny && mp.count(y); i++) t+=y;
        for(int i=0; i<nx && mp.count(x); i++) t+=x;
        return t;
    }
};
