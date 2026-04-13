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
    int n,m;
    ll h;
    cin>>n>>m>>h;
    vector<ll>d(n);
    for(auto &x:d) cin>>x;
    vector<ll>add(n,0);
    vector<int>vis(n,0);
    int ver=1;
    for(int i=0;i<m;i++)
    {
      int b;
      ll c;
      cin>>b>>c;
      --b;
      if(vis[b]!=ver)
      {
        vis[b]=ver;
        add[b]=0;
      }
      add[b]+=c;
      if(d[b]+add[b]>h) ver++;
    }

    for(int i=0;i<n;i++){
      if(vis[i]==ver)cout<<d[i]+add[i]<<" ";
      else cout<<d[i]<<" ";
    }
    cout<<endl;
  }
}
