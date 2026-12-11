#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}
void fast_io() {ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);}

int main(){
  fast_io();
  int t;
  cin>>t;
  while(t--){
    int n;
    ll x;
    cin>>n>>x;
    vector<ll> d(n);
    for(int i=0; i<n; i++) cin>>d[i];
    string ans="";
    ll prev=0;
    bool ok=true;
    for(int i=0; i<n; i++){
      ll v1=d[i], v2=d[i]+x, v3=d[i]*x, b=LLONG_MAX;
      char op=' ';
      if((i==0 || v1>=prev) && v1<b) b=v1, op='-', ok=true;
      if((i==0 || v2>=prev) && v2<b) b=v2, op='+';
      if((i==0 || v3>=prev) && v3<b) b=v3, op='*';
      if(b==LLONG_MAX){
        ok=false;
        break;
      }
      prev=b;
      ans+=op;
    }
    cout<<(ok?ans:"-1")<<endl;
  }
  return 0;
}
