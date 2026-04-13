#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  ll t;
  cin>>t;
  while(t--)
  {
    ll n;
    cin>>n;
    vector<ll> d(n);
    vector<ll> a;
    for(auto &x:d) cin>>x;
    a.push_back(d[0]);
    for(int i=1; i<n; i++)
    {
      if(d[i]<d[i-1])
      {
        a.push_back(d[i]);
        a.push_back(d[i]);
      }
      else a.push_back(d[i]);
    }
    cout<<a.size()<<endl;
    for(int x:a) cout<<x<<" ";
    cout<<endl;
  }
}
