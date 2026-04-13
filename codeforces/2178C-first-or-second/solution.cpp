#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--) {
    int n;
    cin>>n;
    vector<ll> d(n);
    for(int i=0; i<n; i++) cin>>d[i];
    ll s=d[n-1], b=d[n-1], a=0;
    for(int i=n-2; i>=0; i--) 
    {
      a=-s+max(0LL, d[i]+b);
      s+=d[i];
      b=max(b, a+s);
    }
    cout<<a<<endl;
  }
}
