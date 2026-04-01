#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}
int main() {
  int t;
  cin>>t;
  while(t--) {
    int n; cin>>n;
    string s; cin>>s;
    map<char,int> m;
    bool f=true;
    for(auto c:s) {
      m[c]++;
      if(m[c]>2) {
        f=false;
        break;
      }
    }
    cout<<(f?"YES":"NO")<<endl;
  }
}
