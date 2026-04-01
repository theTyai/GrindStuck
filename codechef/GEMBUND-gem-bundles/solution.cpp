#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int r,b,g;
    cin>>r>>b>>g;
    int x=r+b+g;
    int m=min(r,min(b,g));
    if(m==0) cout<<x*3<<endl;
    else cout<<m*10+(x-3*m)*3<<endl;
  }
}
