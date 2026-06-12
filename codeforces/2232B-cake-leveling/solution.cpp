#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) return a; return gcd(b, a%b);}
void fast_io(){ios::sync_with_stdio(0);cin.tie(0);}

int main() {
  fast_io();
  int t;
  cin>>t;
  while(t--){
    int n;
    cin>>n;
    vector<ll> d(n);
    for(int i=0;i<n;i++) cin>>d[i];
    ll ans=d[0],s=0;
    for(int i=0;i<n;i++){
      s+=d[i];
      ans=min(ans,s/(i+1));
      cout<<ans<<(i==n-1?"":" ");
    }
    cout<<endl;
  }
  return 0;
}
