#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n;
    cin>>n;
    if(n%3==0) cout<<0<<endl;
    else if((n+1)%3==0 || ((n/5+1)*5)%3==0) cout<<1<<endl;
    else cout<<2<<endl;
  }
}
