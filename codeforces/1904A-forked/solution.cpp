#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main(){
  int t; cin>>t;
  while(t--){
    long long a,b,xk,yk,xq,yq;
    cin>>a>>b>>xk>>yk>>xq>>yq;

    vector<pair<long long,long long>> mv={
      {a,b},{a,-b},{-a,b},{-a,-b},
      {b,a},{b,-a},{-b,a},{-b,-a}
    };

    set<pair<long long,long long>> K,Q;
    for(auto &p:mv) {K.insert({xk+p.first,yk+p.second}); Q.insert({xq+p.first,yq+p.second});}

    int ans=0;
    for(auto &p:K) if(Q.count(p)) ans++;
    cout<<ans<<endl;
  }
}
