#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0)return a;return gcd(b,a%b);}

int main(){
  int n,q;
  if(cin>>n>>q){
    vector<ll>d(n);    for(int i=0;i<n;i++)cin>>d[i];
    sort(d.begin(),d.end());

    vector<ll>g;
    for(int i=1;i<n;i++)g.push_back(d[i]-d[i-1]);
    sort(g.begin(),g.end());

    vector<pair<ll,int>>qr(q);
    for(int i=0;i<q;i++){cin>>qr[i].first;qr[i].second=i;}
    sort(qr.begin(),qr.end());

    vector<ll>ans(q);
    int gl=g.size(),idx=0;
    ll sum=0;

    for(int i=0;i<q;i++){
      ll x=qr[i].first;
      int id=qr[i].second;
      while(idx<gl&&g[idx]<=x){sum+=g[idx];idx++;}
      ans[id]=sum+(ll)(gl-idx)*x+x;
    }

    for(int i=0;i<q;i++)cout<<ans[i]<<endl;
  }
  return 0;
}
