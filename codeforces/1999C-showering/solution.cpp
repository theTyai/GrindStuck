#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b){return b==0?a:gcd(b,a%b);}
void fast_io(){ios::sync_with_stdio(0);cin.tie(0);}

int main(){
  fast_io();
  int t;
  cin>>t;
  while(t--){
    int n,s,m;
    cin>>n>>s>>m;
    int cur=0;
    bool ok=false;
    for(int i=0;i<n;i++){
      int l,r;
      cin>>l>>r;
      if(l-cur>=s) ok=true;
      cur=r;
    }
    if(m-cur>=s) ok=true;
    cout<<(ok?"YES":"NO")<<endl;
  }
  return 0;
}
