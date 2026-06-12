#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while (t--) {
    ll n,a,b;
    cin>>n>>a>>b;
    ll g=n/3, r=n%3;
    cout<<min({n*a, g*b+r*a, (g+1)*b})<<endl;
  }
}
