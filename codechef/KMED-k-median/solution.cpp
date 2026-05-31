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
    int n,k;
    cin>>n>>k;
    vector<int> d(n);
    for(int &x:d) cin>>x;
    sort(d.begin(),d.end());
    int m=n-k, p=(m-1)/2;
    for(int i=p;i<=n-m+p;i++) if(i==p||d[i]!=d[i-1]) cout<<d[i]<<" ";
    cout<<endl;
  }
}
