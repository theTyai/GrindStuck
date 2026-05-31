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

    bool p=true;
    int l=0,r=n-1;
    while(l<r)
    {
      if(d[l]==d[r]) l++,r--;
      else if(d[l]==k) l++;
      else if(d[r]==k) r--;
      else {p=false; break;}
    }
    cout<<(p?"YES":"NO")<<endl;
  }
}
