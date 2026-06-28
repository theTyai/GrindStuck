#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}
ll lcm(ll a, ll b) {if(a==0 || b==0) {return 0;} return (a/gcd(a, b))*b;}

int main(){
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        ll ans=0;
        for(int b=1; b<=n; ++b){
            ll c= n/b;
            ans+=c*c;
        }
        cout<<ans<<endl;
    }
    return 0;
}
