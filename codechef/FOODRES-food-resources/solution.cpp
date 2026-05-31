#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0)return a;return gcd(b,a%b);}

int main(){
  int n,m;
  cin>>n>>m;
  unordered_map<int,int>f;
  int mx=0;
  for(int i=0;i<n;i++){
    int x;cin>>x;
    f[x]++;
    mx=max(mx,x);
  }
  int ans=0;
  for(int x=mx;x>=1;x--){
    ll p=0;
    for(auto &it:f) p+=(ll)it.second*(it.first/x);
    if(p>=m){ans=x;break;}
  }
  cout<<ans<<endl;
  return 0;
}
