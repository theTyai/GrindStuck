#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll g(ll a,ll b){return b==0?a:g(b,a%b);}

bool f(ll x,ll n,ll k){
    ll q=x/k,r=x%k;
    __int128 s=0;

    for(int i=0;i<r;i++){
        if(q+1>=60) return 0;
        s+=((1LL<<(q+1))-1);
    }

    for(int i=0;i<k-r;i++){
        if(q>=60) return 0;
        s+=((1LL<<q)-1);
    }

    return s<=n;
}

int main(){
    int t;
    cin>>t;
    while(t--){
        ll n,k;
        cin>>n>>k;

        ll l=0,r=min(n,60*k),a=0;
        while(l<=r){
            ll m=(l+r)/2;
            if(f(m,n,k)){
                a=m;
                l=m+1;
            }
            else r=m-1;
        }

        cout<<a<<endl;
    }
}
