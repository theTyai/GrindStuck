#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    ll n, k;
    cin>>n>>k;
    vector<ll> d(n);
    for(auto &x:d) cin>>x;
    sort(d.begin(), d.end());
    ll m=0;
    for(ll x:d) if(x==m) m++;
    cout<<min(m, k-1)<<endl;
  }
  return 0;
}
