#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main(){
  int t;
  cin>>t;
  while(t--){
    int n,m;
    cin>>n>>m;
    vector<int>a(n),b(m);
    for(int &x:a) cin>>x;
    for(int &x:b) cin>>x;
    sort(a.begin(),a.end());
    sort(b.rbegin(),b.rend());
    
    vector<int> cnt(n+1,0);
    for(int x:a) cnt[x]++;
    for(int i=1;i<=n;i++) cnt[i]+=cnt[i-1];
    
    int ans=INT_MAX;
    ll sum=0;
    int mx=0;
    
    for(int k=0;k<=m;k++){
      int ud=k;
      if(sum + mx >= n){
        ans=ud;
        break;
      }
      if(k<m){
        sum+=b[k];
        mx=max(mx, cnt[b[k]]-b[k]);
      }
    }
    if(ans==INT_MAX) cout<<-1<<endl;
    else cout<<ans<<endl;
  }
}
