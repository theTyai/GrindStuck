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
    string a,b;
    cin>>a>>b;
    int a0=0,a1=0,b0=0,b1=0;
    for(char c:a) if(c=='0') a0++; else a1++;
    for(char c:b) if(c=='0') b0++; else b1++;
    cout<<((a0==b0&&a1==b1)?"YES":"NO")<<endl;
  }
}
