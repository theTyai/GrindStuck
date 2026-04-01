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
    cin >> n;
    vector<ll> a(n), b(n);
    for(auto &x:a) cin>>x;
    for(auto &x:b) cin>>x;
    ll dp0 = 1e18, dp1 = 1e18;
    dp0 = min(a[0], b[0]); 
    if(a[0]<=b[0]) dp1=min(dp1, b[0]);
    if(b[0]<=a[0]) dp1=min(dp1, a[0]);

    for(int i=1; i<n; i++) 
    {
        ll next_dp0 = 1e18, next_dp1 = 1e18;
        if(dp0 != 1e18) 
        {
            if(a[i] >= dp0) next_dp0 = min(next_dp0, a[i]);
            if(b[i] >= dp0) next_dp0 = min(next_dp0, b[i]);
        }

        if(dp1 != 1e18) {
            if(a[i] >= dp1) next_dp1 = min(next_dp1, a[i]);
            if(b[i] >= dp1) next_dp1 = min(next_dp1, b[i]);
        }

        if(dp0 != 1e18) {
            if(a[i] >= dp0 && a[i] <= b[i]) next_dp1 = min(next_dp1, b[i]);
            if(b[i] >= dp0 && b[i] <= a[i]) next_dp1 = min(next_dp1, a[i]);
        }

        dp0 = next_dp0;
        dp1 = next_dp1;
    }

    if(dp1 !=1e18) cout<<"Yes";
    else cout<<"No";
    cout<<endl;
  }
  return 0;
}
