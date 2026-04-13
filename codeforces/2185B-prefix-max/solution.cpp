#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n;
    cin>>n;
    vector<ll> d(n);
    for(auto &x:d) cin>>x;
    ll ans=0;
    for(int i=0; i<n; i++){
      for(int j=i; j<n; j++){
        swap(d[i], d[j]);
        ll s=0, mx=0;
        for(int k=0; k<n; k++){
          mx=max(mx, d[k]);
          s+=mx;
        }
        ans=max(ans, s);
        swap(d[i], d[j]); 
      }
    }
    cout<<ans<<endl;
  }
}
