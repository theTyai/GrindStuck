#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0)return a;return gcd(b,a%b);}

int main(){
  int t;
  cin>>t;
  while(t--){
    int n;
    cin>>n;
    vector<ll>d(n);
    for(ll &x:d)cin>>x;

    sort(d.rbegin(),d.rend());

    if(n==2){
      cout<<d[0]<<" "<<d[1]<<"\n";
      continue;
    }

    bool ok=1;
    for(int i=0;i<n-2;i++){
      if(d[i]%d[i+1]!=d[i+2]){
        ok=0;
        break;
      }
    }

    if(ok)
      cout<<d[0]<<" "<<d[1]<<"\n";
    else
      cout<<-1<<"\n";
  }
  return 0;
}
