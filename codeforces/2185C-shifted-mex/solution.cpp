#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n;
    cin>>n;
    vector<int> d(n);
    for(auto &x:d) cin>>x;
    sort(d.begin(),d.end());
    int ans=1,curr=1;
    for(int i=1; i<n; i++){
      if(d[i]==d[i-1]) continue; 
      if(d[i]==d[i-1]+1)curr++;
      else 
      {
        ans=max(ans, curr);
        curr=1;
      }
    }
    cout<<max(ans,curr)<<endl;
  }
}
