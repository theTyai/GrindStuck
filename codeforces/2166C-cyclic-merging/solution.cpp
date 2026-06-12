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
    vector<ll> d(n);
    vector<int> l(n),r(n);
    set<pair<ll,int>> st;
    for(int i=0;i<n;i++){
      cin>>d[i];
      l[i]=(i-1+n)%n;
      r[i]=(i+1)%n;
      st.insert({d[i],i});
    }
    ll ans=0;
    while(st.size()>1){
      auto it=st.begin();
      int i=it->second;
      st.erase(it);
      int L=l[i],R=r[i];
      ans+=max(min(d[L],d[R]),d[i]);
      r[L]=R;
      l[R]=L;
    }
    cout<<ans<<endl;
  }
  return 0;
}
