#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int a,b;
    cin>>a>>b;
    if((a/b)%2==0&&(a/b)*b==a) cout<<"YES"<<endl;
    else cout<<"NO"<<endl;
  }
}
