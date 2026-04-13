#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  ll n,m=INT_MAX;
  cin>>n;
  vector<ll> d(n);
  for(auto &x:d) {cin>>x; m=min(m, abs(x-0));}
  cout<<m<<endl;
}
