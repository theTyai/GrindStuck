#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0)return a;return gcd(b,a%b);}

int main()
{
  int t;
  cin>>t;
  while(t--)
  {
    ll n,m,a,b;
    cin>>n>>m>>a>>b;
    if(gcd(n,a)==1 && gcd(m,b)==1 && gcd(n,m)<=2) cout<<"YES"<<endl;
    else cout<<"NO"<<endl;
  }
}
