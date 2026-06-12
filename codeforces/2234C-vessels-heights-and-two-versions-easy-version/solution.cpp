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
    vector<ll> h(n);
    for(ll &x:h)cin>>x;
    for(int i=0;i<n;i++){
      vector<ll> w(n,0);
      ll mx=0;
      for(int k=1;k<n;k++){
        int p=(i+k-1)%n;
        int c=(i+k)%n;
        mx=max(mx,h[p]);
        w[c]=mx;
      }
      mx=0;
      for(int k=1;k<n;k++){
        int c=(i-k+n)%n;
        mx=max(mx,h[c]);
        w[c]=min(w[c],mx);
      }

      ll ans=0;
      for(ll x:w)ans+=x;
      cout<<ans<<(i==n-1?'\n':' ');
    }
  }
  return 0;
}
