#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--) {
    int n;
    cin>>n;
    string s;
    cin>>s;
    int o=0, z=0, g=0;
    for(char c : s) {
      if(c=='1') o++;
      else z++;
      if(o>=z) g++;
    }
    cout<<g<<endl;
  }
}
