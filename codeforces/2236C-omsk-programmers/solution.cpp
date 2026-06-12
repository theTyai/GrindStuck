#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

vector<pair<ll,ll>> g(ll x,ll k){
    vector<pair<ll,ll>> v;
    ll c=0;
    while(1){
        v.push_back({x,c});
        if(!x)break;
        x/=k;c++;
    }
    return v;
}

int main(){
    int t;
    cin>>t;
    while(t--){
        ll a,b,x;cin>>a>>b>>x;
        auto A=g(a,x),B=g(b,x);
        ll ans=LLONG_MAX;
        for(auto [i,ci]:A){
            for(auto [j,cj]:B){
                ll k=max(i,j);
                ans=min(ans,ci+cj+(k-i)+(k-j));
            }
        }
        cout<<ans<<endl;
    }
}
