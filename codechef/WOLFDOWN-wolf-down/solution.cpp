#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n; cin>>n;
    string s; cin>>s;
    int c=0;
    for(char x:s) if(x=='0') c++; else break;
    cout<<c<<endl;
  }
}
