#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n, m=INT_MAX;
    cin>>n;
    vector<int> d(n);
    bool f=true;
    for(auto &x:d) cin>>x;
    for(int i=0; i<n-1; i++)
    {
      if(d[i]>d[i+1]) f=false; 
      m=min(d[i+1]-d[i],m);
    }
    cout<<(f?(m/2)+1:0)<<endl;
  }
}
