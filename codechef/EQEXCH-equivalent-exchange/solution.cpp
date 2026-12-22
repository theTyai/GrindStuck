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
    
    int c=0, mn=0, mx=k; 
    for(int i=0; i<n; ++i) {
      c+=d[i];
      mn=max(mn, -c);
      mx=min(mx, k - c);
    }
    cout<<((mn<=mx)?"YES":"NO")<<endl;
  }
}
