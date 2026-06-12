#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) return a; return gcd(b, a%b);}
void fast_io(){ios::sync_with_stdio(0);cin.tie(0);}

int main() {
  fast_io();
  int t;
  cin>>t;
  while(t--){
    int n;
    cin>>n;
    vector<ll> d(n);
    for(int i=0;i<n;i++) cin>>d[i];
    sort(d.begin(),d.end());
    int s=n;
    for(int i=0;i<n;){
      int j=i;
      while(j<n&&d[j]==d[i]) j++;
      s=min(s,max(i,n-j));
      i=j;
    }
    cout<<s<<endl;
  }
  return 0;
}
