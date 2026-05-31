#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){return b==0?a:gcd(b,a%b);}
void fast_io(){ios::sync_with_stdio(0);cin.tie(0);}

int main(){
  fast_io();
  int t;
  cin>>t;
  while(t--){
    int n;
    ll k,ans=-1,min_moves=2e18;
    cin>>n>>k;
    for(int i=0;i<n;i++){
      ll p;
      cin>>p;
      if(k%p==0){
        ll moves=k/p;
        if(moves<min_moves) min_moves=moves,ans=p;
      }
    }
    cout<<ans<<endl;
  }
  return 0;
}
