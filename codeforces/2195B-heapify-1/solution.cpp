#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);
  int t;
  cin>>t;
  while(t--)
  {
    int n;
    cin>>n;
    bool f=1;
    for(int i=1;i<=n;i++){
      int x;
      cin>>x;
      int u=i,v=x;
      while(!(u&1))u>>=1;
      while(!(v&1))v>>=1;
      if(u!=v)f=0;
    }
    if(f)cout<<"YES\n";
    else cout<<"NO\n";
  }
  return 0;
}
