#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t;
  cin>>t;
  while(t--) {
    int n;
    cin>>n;
    int l=1<<n;
    for(int k=n; k>=1; k--) {
      int step = 1<<(k+1);
      for(int i=(1<<k)-1; i<l; i+=step) cout<<i<<" ";
    }
    for(int i=0; i<l; i+=2) cout<<i<<(i+2<l?" ":"\n");
  }
  return 0;
}
