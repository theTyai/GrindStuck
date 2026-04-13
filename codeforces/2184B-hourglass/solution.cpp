#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    ll s,k,m;
    cin>>s>>k>>m;
    ll f=m/k, fall=m%k, top;
    if(s<=k) top=s;
    else top=(f%2==0?s:k);
    ll ans=top-fall;
    if(ans<0) ans=0;
    cout<<ans<<"\n";
  }
}
