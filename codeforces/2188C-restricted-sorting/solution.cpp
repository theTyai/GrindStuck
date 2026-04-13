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
    vector<int>d(n),p;
    for(auto &x:d) cin>>x;
    p=d;
    sort(p.begin(),p.end());
    int ans=2e9; 
    bool sorted=true; 
    for(int i=0;i<n;i++) 
    { 
      if(d[i]!=p[i]) 
      {
        sorted=false;
        ans=min(ans, max(abs(d[i]-p[0]), abs(d[i]-p[n-1])));
      }
    }
    cout<<(sorted?-1:ans)<<"\n";
  }
}
