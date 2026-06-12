#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n; 
    cin>>n;
    vector<ll> a(n), b(n);
    for(auto &x:a) cin>>x;
    for(auto &x:b) cin>>x;
    ll s=0, mx=INT_MIN;
    for(int i=0; i<n; i++) {
      s+=max(a[i], b[i]);
      mx=max(mx, min(a[i], b[i]));
    }
    cout<<s+mx<<endl;
  }
}
