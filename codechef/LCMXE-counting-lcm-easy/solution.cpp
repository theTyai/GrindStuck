#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    ll z;
    cin>>z;
    ll c=0;
    for(ll a=1; a<=z; a++) for(ll b=1; a*b<=z; b++) if(gcd(a,b)==1) c+=(z/(a*b));
    cout<<z*z-c<<endl;
  }
}
