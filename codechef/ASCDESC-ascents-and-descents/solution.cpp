#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main()
{
  int n;
  ll k;
  cin>>n>>k;
  int s=sqrt(n);
  vector<int> ans;
  for(int i=s;i>=1;i--) for(int j=i;j<=n;j+=s)ans.push_back(j);
  for(int i=0;i<n;i++)cout<<ans[i]<<(i==n-1?"":" ");
  cout<<endl;
}
