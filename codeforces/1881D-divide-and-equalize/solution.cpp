#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0)return a;return gcd(b,a%b);}
void fast_io(){ios::sync_with_stdio(0);cin.tie(0);}

int main(){
  fast_io();
  int t;
  cin>>t;
  while(t--){
    int n;
    cin>>n;
    vector<int> d(n);
    unordered_map<int,int> mp;
    for(int i=0;i<n;i++){
      cin>>d[i];
      int val=d[i];
      for(int j=2;j*j<=val;j++){
        while(val%j==0){
          mp[j]++;
          val/=j;
        }
      }
      if(val>1) mp[val]++;
    }
    bool ok=1;
    for(auto const& [p,count]:mp) if(count%n!=0) ok=0;
    cout<<(ok?"YES":"NO")<<endl;
  }
  return 0;
}
