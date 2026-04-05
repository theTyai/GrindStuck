class Solution {
public:
    vector<int> findGoodIntegers(int n) {
        int l=cbrt(n);
        unordered_map<int,int> m;
        for(int a=1; a<=l; a++){
            for(int b=a; b<=l; b++){
                int x=a*a*a+b*b*b;
                if(x<=n) m[x]++;
            }
        }
        vector<int> ans;
        for(auto &p:m) if(p.second>=2) ans.push_back(p.first);
        sort(ans.begin(), ans.end());
        return ans;
    }
};
