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
    for(char ch:s) assert(ch=='s'||ch=='u');
    int a=0,c=0;
    if(s[0]=='u') {
      a++;
      s[0]='s';
    }
    if(s[s.length()-1]=='u') {
      a++;
      s[s.length()-1]='s';
    }
    for(int i=0; i<s.length(); i++) {
      if(s[i]=='u') c++;
      else {
        a+=c/2;
        c=0;
      }
    }
    cout<<a<<endl;
  }
}
