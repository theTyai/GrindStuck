#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    string s;
    cin>>s;
    int c=0;
    for(int i=0; i<s.length()-1; i++) if(s[i]=='<' && s[i+1]=='>') c++;
    cout<<c<<endl;
  }
}
