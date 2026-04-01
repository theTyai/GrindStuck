#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int a,b,c;
    cin>>a>>b>>c;
    if(a*b<=c*c) cout<<0<<endl;
    else 
    {
      if(min(a,b)>c*c) cout<<2<<endl;
      else cout<<1<<endl;
    }
  }
}
