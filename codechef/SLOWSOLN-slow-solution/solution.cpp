#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int mt,mn,sn;
    cin>>mt>>mn>>sn;
    int m=sn/mn;
    int r=sn-mn*m;
    cout<<((m<mt)?(mn*mn*m+r*r):(mn*mn*mt))<<endl;
  }
}
