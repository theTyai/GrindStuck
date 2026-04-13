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
    bool f=false;
    for (int i=0; i<n; i++) {
      int a;
      cin>>a;
      if(a==67) f=true; 
    }
    cout<<(f?"YES":"NO")<<endl;
  }
  return 0;
}
