#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    ll n,k;
    cin>>n>>k;
    if(n%2==0) cout<<"YES"<<endl;
    else
    {
      if(k%2==0) cout<<"NO"<<endl;
      else cout<<"YES"<<endl;
    }
  }
}
