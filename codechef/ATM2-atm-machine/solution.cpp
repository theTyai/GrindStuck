#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    string ans="";
    int n,k;
    cin>>n>>k;
    vector<int> d(n);
    for(auto &x:d) cin>>x;
    for(auto x:d)
    {
      if(x<=k){k-=x; ans+='1';}
      else ans+='0';
    }
    cout<<ans<<endl;
  }
}
