#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n,m,x;
    cin>>n>>m>>x;
    int r=(x+m-1)/m;
    cout<<min(r,n-r+1)<<endl;
  }
}
