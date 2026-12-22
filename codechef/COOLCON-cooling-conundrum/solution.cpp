#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int x,y;
    cin>>x>>y;
    ll t=0;
    for(int i=x; i>y; --i) t+=(i+9)/10;
    cout<<t<<endl;
  }
}
