#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0)return a;return gcd(b,a%b);}
int main()
{
  int t;
  cin>>t;
  while(t--)
  {
    int n,k,p;
    cin>>n>>k;
    vector<int> d(n);
    for(int &x:d) cin>>x;
    cin>>p;
    p--;
    int x=d[p],l=0,r=0,c=x;
    for(int i=p-1;i>=0;i--) if(d[i]!=c) l++, c=1-c;
    c=x;
    for(int i=p+1;i<n;i++) if(d[i]!=c) r++, c=1-c;
    int ans=max(l,r);
    if(ans%2!=0) ans++;
    cout<<ans<<endl;
  }
}
