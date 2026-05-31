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
    int a=0;
    for(int i=1; i<=n; i++) {
      int p;
      cin>>p;
      if(p==n-i+1) a++;
    }
    cout<<a<<endl;
  }
  return 0;
}
