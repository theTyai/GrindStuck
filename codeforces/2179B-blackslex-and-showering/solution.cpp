#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main()
{
  int t;
  cin>>t;
  while(t--){
    int n; cin>>n;
    vector<ll>a(n);
    for(auto &x:a) cin>>x;

    ll s=0;
    for(int i=1;i<n;i++) s+=abs(a[i]-a[i-1]);

    ll ans=s;
    ans=min(ans,s-abs(a[1]-a[0]));
    ans=min(ans,s-abs(a[n-1]-a[n-2]));

    for(int i=1;i<n-1;i++) ans=min(ans,s-abs(a[i]-a[i-1])-abs(a[i+1]-a[i])+abs(a[i+1]-a[i-1]));

    cout<<ans<<endl;
  }
  return 0;
}
