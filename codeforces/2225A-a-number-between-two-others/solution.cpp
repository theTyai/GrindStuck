#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b){return b == 0 ? a : gcd(b, a % b);}
void fast_io(){ios::sync_with_stdio(0); cin.tie(0);}

int main(){
  fast_io();
  int t;
  cin >> t;
  while(t--){
    ll x, y;
    cin >> x >> y;
    cout << ((y / x > 2) ? "YES" : "NO") << endl;
  }
  return 0;
}
