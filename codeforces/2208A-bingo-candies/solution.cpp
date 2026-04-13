#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() 
{
  int t;
  cin>>t;
  while(t--) 
  {
    int n;
    cin>>n;
    map<int,int> counts;
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) {int a; cin>>a; counts[a]++;}
    bool p=true;
    for(auto &d:counts) if(d.second>(n*n-n)) {p=false; break;}
    if(n==1) p=false;
    if(p) cout<<"YES"<<endl;
    else cout<<"NO"<<endl;
  }
  return 0;
}
