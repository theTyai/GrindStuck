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
    vector<int>a(n);
    for(int &x:a) cin>>x;
    ll ans=0;
    int mn=INT_MAX;
    for(int i=0;i<n;i++) mn=min(mn,a[i]), ans+=mn;
    cout<<ans<<endl;
  }
}
