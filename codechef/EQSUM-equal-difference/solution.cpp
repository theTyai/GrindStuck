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
    map<int, ll> f;
    ll vp=0;
    for(int i=1; i<=n; i++) {
      int a;
      cin>>a;
      vp+=f[a-i];
      f[a-i]++;
    }
    cout<<vp<<endl;
  }
  return 0;
}
