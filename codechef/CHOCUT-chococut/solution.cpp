#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n,m,k;
    cin>>n>>m>>k;
    int ans=0, t=n*m;
    if(k==0) {cout<<t<<endl; continue;}
    for(int i=1; i<=n; i++)
    {
      if(i*m>=k) ans=max(ans,t-i*m);
    }
    for(int i=1; i<=m; i++)
    {
      if(n*i>=k) ans=max(ans,t-n*i);
    }
    cout<<ans<<endl;
  }
}
