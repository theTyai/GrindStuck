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
    string s;
    cin>>s;
    bool c3=false;
    int c=0,i=0;
    while(i<n)
    {
      if(s[i]=='.'&&s[i+1]=='.'&&s[i+2]=='.'&&i+2<n) {c3=true; break;}
      if(s[i]=='.') c++;
      i++;
    }
    if(c3) cout<<2<<endl;
    else cout<<c<<endl;
  }
}
