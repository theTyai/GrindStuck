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
    int m=d[0];
    for(int i=0; i<n-1; i++) m=max(m, d[i+1]-d[i]);
    int ans=max(m, 2*(k-d[n-1]));
    cout<<ans<<endl;
  }
}
