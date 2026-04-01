#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n,k;
    cin>>n>>k;
    vector<int> d(n);
    for(auto &x:d) cin>>x;
    int c=0,i=0;
    bool e=true;
    while(i<n)
    {
      int x=c+d[i];
      if(x<k) {e=false; break;}
      else c=x-k;
      i++;
    }
    if(e) cout<<"YES"<<endl;
    else cout<<"NO "<<i+1<<endl;
  }
  
}
