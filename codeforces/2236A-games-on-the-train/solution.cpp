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
    for(int &x:d) cin>>x;
    int mn=7, mx=0; 
    for(int x:d) mn=min(x,mn), mx=max(x,mx);
    cout<<(mx-mn+1)<<endl;
  }
}
