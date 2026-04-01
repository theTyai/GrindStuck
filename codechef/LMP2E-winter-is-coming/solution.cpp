#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--) {
    int n,a,b,c=0;
    bool w=false;
    cin>>n>>a>>b;
    vector<int> d(n);
    for(auto &x:d) cin>>x;
    for(auto x:d) {
      if(x<a && !w){c++;w=true;}
      else if(x>b) w=false;
    }
    cout<<c<<endl;
  }
}
