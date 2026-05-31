#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() 
{
  int t;
  cin>>t;
  while(t--) 
  {
    int n;
    cin>>n;
    vector<pair<int,int>> v;
    for(int i=0;i<n;i++) 
    {
      int a,b,c;
      cin>>a>>b>>c;
      v.push_back({a,i});
      v.push_back({b,i});
      v.push_back({c,i});
    }
    sort(v.begin(),v.end());
    int ans=2e9+7;
    vector<int> c(n,0);
    int cnt=0,l=0;
    for(int r=0;r<3*n;r++) {
      if(c[v[r].second]==0) cnt++;
      c[v[r].second]++;
      while(cnt==n) {
        ans=min(ans,v[r].first-v[l].first);
        c[v[l].second]--;
        if(c[v[l].second]==0) cnt--;
        l++;
      }
    }
    cout<<ans<<endl;
  }
}
