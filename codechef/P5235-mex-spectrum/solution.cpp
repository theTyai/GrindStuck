#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--) {
    int n;
    cin>>n;
    vector<int> c(n+1,0);
    for(int i=0;i<n;i++) {
      int v;
      cin>>v;
      c[v]++;
    }
    int m=0;
    for(int k=0;k<=n;k++) {
      cout<<max(m,c[k])<<" ";
      if(c[k]==0) m++;
    }
    cout<<endl;
  }
  return 0;
}
