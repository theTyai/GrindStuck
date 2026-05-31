#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n,m;
    cin>>n>>m;
    if(n%2!=0) n=(n+1)/2;
    else n/=2;
    if(m%2!=0) m=(m+1)/2;
    else m/=2;
    cout<<m*n<<endl;
  }
}
