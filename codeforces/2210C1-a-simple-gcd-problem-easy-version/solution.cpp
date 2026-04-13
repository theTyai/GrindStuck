#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}
ll get_lcm(ll a, ll b) {return (a/gcd(a, b))*b;}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n;
    cin>>n;
    vector<ll> a(n);
    for(auto &x:a) cin>>x;
    vector<ll> b(n);
    for(auto &x:b) cin>>x; 
    int ans=0;
    for(int i=0; i<n; i++) 
    {
      if(i==0 && a[0]>gcd(a[0], a[1])) ans++;
      else if(i==n-1 && a[n-1] > gcd(a[n-2], a[n-1])) ans++;
      else {
        ll g1=gcd(a[i-1], a[i]), g2=gcd(a[i], a[i+1]), L=get_lcm(g1, g2);
        if(a[i]>L) ans++;
      }
    }
    cout<<ans<<endl;
  }
}
