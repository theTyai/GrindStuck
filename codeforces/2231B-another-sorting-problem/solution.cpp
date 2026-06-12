#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0)return a;return gcd(b,a%b);}

int main(){
  int t;
  cin>>t;
  while(t--){
    int n;
    cin>>n;
    vector<ll> d(n);
    ll mx=0, k=0;
    for(auto &x:d){
      cin>>x;
      mx=max(mx, x);
      k=max(k, mx-x);
    }
    for(int i=1; i<n; i++) if(d[i]<d[i-1]) d[i]+=k;
    bool ans=true;
    for(int i=1; i<n; i++) if(d[i]<d[i-1]) ans=false;
    cout<<(ans?"YES":"NO")<<endl;
  }
}
