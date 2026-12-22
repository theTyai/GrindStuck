#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}
void fast_io() {ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);}

int main(){
  fast_io();
  int t;
  cin>>t;
  while(t--){
    ll n, k;
    cin>>n>>k;
    vector<ll> p(n);
    for(ll& x:p) cin>>x;
    vector<ll> d(n);
    ll mn=LLONG_MAX;
    for(int i=0; i<n; i++){
      ll prev=(i==0)?p[n-1]:p[i-1];
      d[i]=k+prev-p[i];
      if(d[i]<mn) mn=d[i];
    }
    if(mn<=0) cout<<-1<<endl;
    else{
      for(int i=0; i<n; ++i) cout<<d[i]<<(i+1==n?'\n':' ');
    }
  }
  return 0;
}
