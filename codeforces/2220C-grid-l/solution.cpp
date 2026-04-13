#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0){return a;}return gcd(b,a%b);}

int main(){
  int t;
  cin>>t;
  while(t--){
    ll p,q;
    cin>>p>>q;
    ll k=2*(p+2*q)+1;
    int f=0;
    for(ll i=3;i*i<=k;i+=2){
      if(k%i==0){
        ll n=(i-1)/2,m=(k/i-1)/2;
        if(n>0&&m>0&&q<=n*(m+1)&&q<=m*(n+1)) {cout<<n<<" "<<m<<endl; f=1; break;}
      }
    }
    if(!f)cout<<"-1"<<endl;
  }
  return 0;
}
