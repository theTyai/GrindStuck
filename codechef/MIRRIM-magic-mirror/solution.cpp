#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n;
    cin>>n;
    vector<int> d(n);
    for(auto &x:d) cin>>x;
    int r=n/2, l=r-1;
    bool c=true;
    while(l>0 && r<n-1)
    {
      if(abs(d[l]-d[l-1])!=abs(d[r]-d[r+1])) {c=false; break;}
      l--;
      r++;
    }
    cout<<(c?"YES":"NO")<<endl;
  }
}
