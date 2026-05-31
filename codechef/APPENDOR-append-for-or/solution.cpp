#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){return b==0?a:gcd(b,a%b);}
void fast_io(){ios::sync_with_stdio(0);cin.tie(0);}

int main(){
  fast_io();
  int t;
  cin >> t;
  while(t--){
    int n, y;
    cin >> n >> y;
    int curr_or = 0;
    for(int i = 0; i < n; i++){
      int a;
      cin >> a;
      curr_or |= a;
    }
    ((curr_or | y) != y) ? cout << -1 << endl : cout << (y ^ curr_or) << endl;
  }
  return 0;
}
