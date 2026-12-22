#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){return b?gcd(b,a%b):a;}

int main(){
  int t;
  cin>>t;
  while(t--){
    ll a,b,c;
    cin>>a>>b>>c;
    if(a==b){cout<<0<<endl;continue;}
    if(gcd(a,c)==gcd(b,c)){cout<<1<<endl;continue;}
    if(gcd(a,c+1)==gcd(b,c+1)){cout<<2<<endl;continue;}
    cout<<3<<endl;
  }
}
