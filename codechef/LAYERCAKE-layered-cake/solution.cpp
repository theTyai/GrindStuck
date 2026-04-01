#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n,m,c=0;
    cin>>n>>m;
    vector<int> d1(n), d2(m);
    for(auto &x:d1) cin>>x;
    for(auto &x:d2) cin>>x;
    for(int x:d2){
      for(auto y:d1) if(y>x) c++;
    }
    cout<<c<<endl;
  }
}
