#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main(){
  int t;
  cin>>t;
  while(t--){
    int n,x,k;
    cin>>n>>x>>k;
    map<int,int> mp;
    for(int i=0;i<n;i++){
      int a;
      cin>>a;
      mp[a]++;
    }
    vector<int> v;
    for(auto it=mp.rbegin(); it!=mp.rend(); it++) v.push_back(it->second);
    int s=0, sz=v.size();
    for(int i=0; i<min(sz,k); i++) s+=v[i];
    if(s>x) cout<<x<<endl;
    else cout<<s<<endl;
  }
  return 0;
}
