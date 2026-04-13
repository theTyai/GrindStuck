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
    vector<int> d(n);
    int o=0;
    for(auto &x:d) {cin>>x; if(x%2!=0) o++;}
    if(o%2==0) cout<<"YES"<<endl;
    else cout<<"NO"<<endl;
  }
  return 0;
}
