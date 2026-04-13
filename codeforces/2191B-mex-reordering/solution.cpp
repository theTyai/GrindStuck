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
    vector<int> d(n);
    int z=0, o=0;
    for(auto &x:d){
      cin>>x;
      if(x==0) z++;
      if(x==1) o++;
    }
    if(z==0) cout<<"NO"<<endl;
    else {
      if(o>0 || z==1) cout<<"YES"<<endl;
      else cout<<"NO"<<endl;
    }
  }
}
