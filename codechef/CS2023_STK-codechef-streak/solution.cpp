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
    vector<int> a(n), b(n);
    for(auto &x:a) cin>>x;
    for(auto &x:b) cin>>x;
    int c=0, d=0, e=0;
    for(int x:a) if(x!=0) d++; else {c=max(c,d);d=0;}
    c=max(c,d);
    d=0;
    for(int x:b) if(x!=0) d++; else {e=max(e,d);d=0;}
    e=max(e,d);
    if(c>e) cout<<"Om"<<endl;
    else if(c<e) cout<<"Addy"<<endl;
    else cout<<"Draw"<<endl;
  }
}
