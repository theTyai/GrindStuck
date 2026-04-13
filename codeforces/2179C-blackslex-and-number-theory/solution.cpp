#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main()
{
  int t;
  cin>>t;
  while(t--){
    int n;
    cin>>n;
    vector<ll> d(n);
    for(auto &x:d) cin>>x;
    sort(d.begin(),d.end());
    ll k1=d[0];
    ll k2=d[1]-d[0];
    cout<<max(k1,k2)<<endl;
  }
  return 0;
}
