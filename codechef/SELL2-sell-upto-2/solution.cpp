#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0)return a;return gcd(b,a%b);}

int main()
{
  int t;
  cin>>t;
  while(t--)
  {
    int n;
    cin>>n;
    vector<int> d(n);
    for(auto &x:d) cin>>x;
    vector<int>p;
    ll ans=0;
    for(int i=n-1;i>=0;i--){
      p.push_back(d[i]);
      p.push_back(d[i]);
      sort(p.begin(),p.end());
      ans+=p.back();
      p.pop_back();
    }
    cout<<ans<<endl;
  }
  return 0;
}
