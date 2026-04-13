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
    ll n,k,s=0,x;
    cin>>n>>k;
    for(int i=0;i<n;i++) cin>>x, s+=x;
    if(s%2!=0||n%2==0||k%2==0)cout<<"YES"<<endl;
    else cout<<"NO"<<endl;
  }
}
