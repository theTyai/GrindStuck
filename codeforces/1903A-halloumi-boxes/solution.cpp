#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n,k;
    cin>>n>>k;
    vector<int> d(n);
    for(int &x:d) cin>>x;
    bool s=true;
    for(int i=1; i<n; i++) if(d[i-1]>d[i]) {s=false; break;}
    if(s || k>1) cout<<"YES"<<endl;
    else cout<<"NO"<<endl;
  }
}
