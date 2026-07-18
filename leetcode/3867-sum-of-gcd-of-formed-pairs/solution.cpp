#define ll long long
class Solution {
public:
    ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}
    long long gcdSum(vector<int>& nums) {
        vector<int> g;
        int mx=0;
        for(int x:nums) mx=max(mx,x), g.push_back(gcd(x,mx));
        sort(g.begin(),g.end());
        long long s=0;
        int l=0,r=g.size()-1;
        while(l<r) s+=gcd(g[l],g[r]), l++, r--;
        return s;
    }
};
