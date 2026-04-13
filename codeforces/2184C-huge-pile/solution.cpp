#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) return a; return gcd(b,a%b);}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin>>t;
  while(t--)
  {
    ll n,k;
    cin>>n>>k;

    if(n==k){
      cout<<0<<"\n";
      continue;
    }
    if(n<k){
      cout<<-1<<"\n";
      continue;
    }

    ll ans=-1;
    for(int steps=1; steps<=32; steps++)
    {
      ll pw=(1LL<<steps), mn=n/pw, mx=(n+pw-1)/pw;
      if(k>=mn && k<=mx)
      {
        ans=steps;
        break;
      }
      if(mx<k) break;
    }
    cout<<ans<<"\n";
  }
}
