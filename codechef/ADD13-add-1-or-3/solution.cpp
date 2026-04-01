#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    ll n,m;
    cin>>n>>m;
    ll i=min(n,m/3);
    ll s=n+2*i;
    if(m>=n && s>=m && (s-m)%2==0) cout<<"YES"<<endl;
    else cout<<"NO"<<endl;
  }
  return 0;
}
