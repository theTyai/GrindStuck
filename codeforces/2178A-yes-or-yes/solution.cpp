#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--) {
    string s;
    cin>>s;
    int c=0;
    for(int i=0; i<s.length(); i++) {
      if(s[i]=='Y') c++;
    }
    if(c<=1) cout<<"YES"<<endl;
    else cout<<"NO"<<endl;
  }
}
