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
    int m=INT_MAX;
    for(int i=0; i<n-1; i++)
    {
      m=min(m,d[i]+d[i+1]);
    }
    cout<<m<<endl;
  }
}
