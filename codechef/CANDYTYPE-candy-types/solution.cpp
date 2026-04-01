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
    map<int,int>m;
    for(int i=0;i<n;i++){int x;cin>>x; m[x]++;}
    int ans=-1,mx=-1;
    for(auto p:m){
      if(p.second>mx)
      {
        mx=p.second;
        ans=p.first;
      }
    }
    cout<<ans<<endl;
  }
}
