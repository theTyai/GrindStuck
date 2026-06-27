#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll g(ll a,ll b){return b==0?a:g(b,a%b);}
const ll M=998244353;

ll p(ll a,ll b){
    ll r=1;
    a%=M;
    while(b){
        if(b&1) r=r*a%M;
        a=a*a%M;
        b/=2;
    }
    return r;
}

int main() {
    int t;
    cin>>t;
    while(t--) {
        ll n, m, r, c;
        cin>>n>>m>>r>>c;
        ll f=(n-r+1)*(c-1)+(m-c+1)*(r-1)+(r-1)*(c-1);
        cout<<p(2, f)<<endl;
    }
    return 0;
}
