#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    ll n,x,y,z;
    cin>>n>>x>>y>>z;
    ll no_ai=(n+(x+y)-1)/(x+y), with_ai, b4r_ai = z * x;
    if (b4r_ai>=n) with_ai=(n+x-1)/x;
    else{
      ll r=n-b4r_ai, t=x+10*y;
      with_ai=z+(r+t-1)/t;
    }
    cout<<min(no_ai,with_ai)<<endl;
  }
}
