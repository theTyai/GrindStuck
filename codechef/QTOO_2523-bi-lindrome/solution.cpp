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
    unordered_map<char, int> mp;
    bool f=false;
    for(char c:s) {mp[c]++; if(mp[c]==2) {f=true; break;}}
    cout<<(f?n-2:-1)<<endl;
  }
}
