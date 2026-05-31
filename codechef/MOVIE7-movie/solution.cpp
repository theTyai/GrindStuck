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
    ll n,m,a,b,c;
    cin>>n>>m>>a>>b>>c;
    ll k=min(n,m);
    cout<<(k*c+(n-k)*a+(m-k)*b)<<endl;
  }
}
