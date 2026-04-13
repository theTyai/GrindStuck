#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n,x;
    cin>>n>>x;
    if(n%x==0) cout<<2<<endl,cout<<1<<' '<<n-1<<endl;
    else cout<<1<<endl,cout<<n<<endl;
  }
}
