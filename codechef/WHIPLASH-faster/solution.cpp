#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}
void fast_io() {ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);}

int main() {
  fast_io();
  int t;
  cin>>t;
  while(t--){
    ll n, s;
    cin>>n>>s;
    vector<ll> d(n), a(n);
    for(ll &x:d) cin>>x;
    for(ll &x:a) cin>>x;
    ll ans=0;
    for(int i=0; i<n; i++){
      if(a[i]>3*d[i]){
        ans=-1;
        break;
      }else if(a[i]>d[i]){
        ll need=(a[i]-d[i]+1)/2;
        if(need>ans) ans=need;
      }
    }
    
    cout<<((ans==-1)?-1:(s+4*ans))<<endl;
  }
  return 0;
}
