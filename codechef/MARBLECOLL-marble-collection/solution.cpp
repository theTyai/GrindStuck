#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main(){
  int t;
  cin>>t;
  while(t--){
    int n;
    cin>>n;
    vector<int>d(n);
    for(int &x:d) cin>>x;
    sort(d.begin(),d.end());
    ll ans=d[0];
    for(int i=1; i<n; i++) if(2*d[0]<=d[i]) ans+=2*d[0]; else ans+=d[i];
    cout<<ans<<endl;
  }
}
