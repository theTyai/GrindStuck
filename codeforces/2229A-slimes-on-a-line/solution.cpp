#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n,mx=INT_MIN,mn=INT_MAX;
    cin>>n;
    vector<int> d(n);
    for(int &x:d)
    {
      cin>>x;
      mx=max(mx,x);
      mn=min(x,mn);
    }
    int avg=(mx+mn)/2;
    cout<<max(mx-avg, avg-mn)<<endl;
  }
}
