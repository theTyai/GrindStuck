#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--){
    int n;
    cin>>n;
    ll s=0, o=0;
    for(int i=0; i<n; i++){
      ll a;
      cin>>a;
      s+=a;
      o|=a;
    }
    cout<<((s==o)?"YES":"NO")<<endl;
  }
}
