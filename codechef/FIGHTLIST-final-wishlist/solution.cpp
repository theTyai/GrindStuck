#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}
void fast_io() {ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);}

int main(){
  fast_io();
  int t;
  cin>>t;
  while(t--){
    int n;
    cin>>n;
    vector<int> p(n), b(n);
    for(int& x:p) cin>>x;
    int ans=0;
    for(int& x:b) cin>>x, ans+=x;
    for(int i=0; i<n; i++){
      if(b[i]==1 || p[i]==n) continue;
      int mx=0, j=i;
      while(j<n && b[j]==0 && p[j]!=n) mx=max(mx, p[j]), j++;
      int lim=0;
      if(i>0 && b[i-1]==1) lim=max(lim, p[i-1]);
      if(j<n && b[j]==1) lim=max(lim, p[j]);
      if(lim==0 || mx>lim) ans++;
      i=j-1;
    }
    cout<< ans<<endl;
  }
  return 0;
}
