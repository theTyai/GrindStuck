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
    int r=n/2;
    if(r==k || (n-r)==k) cout<<"YES"<<endl;
    else cout<<"No"<<endl;
  }
}
