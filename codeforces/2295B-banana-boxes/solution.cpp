#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}
void fast_io() {ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);}

int main() {
  fast_io();
  int t;
  cin>>t;
  while(t--) {
    int n;
    cin>>n;
    vector<int> d(n);
    unordered_map<int, int> mp;
    for(int i=0; i<n; i++) cin>>d[i], mp[d[i]]=i;
    sort(d.begin(), d.end());
    int cur=0;
    ll ans=0;
    for(int i=n-1; i>=0; i--) ans+=abs(cur-mp[d[i]]), cur=mp[d[i]];
    cout<<ans<<endl;
  }
  return 0;
}
