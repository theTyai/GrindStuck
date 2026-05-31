#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n,x,y;
    cin>>n>>x>>y;
    string s;
    cin>>s;
    int o=0,z=0;
    for(char c:s) if(c=='1') o++; else z++;
    if(o>0 && z>0) cout<<min(x,y)<<endl;
    else cout<<0<<endl;
  }
}
