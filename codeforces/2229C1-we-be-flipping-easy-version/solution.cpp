#include <bits/stdc++.h>
using namespace std;
#define ll long long
void fast_io(){ios::sync_with_stdio(0);cin.tie(0);}

int main(){
  fast_io();
  int t;
  cin >> t;
  while(t--){
    int n;
    cin >> n;
    vector<ll> a(n);
    for(int i=0; i<n; i++) cin >> a[i];
    vector<int> b;
    int flips = 0;
    for(int i=n-1; i>=0; i--){
      ll cur = a[i];
      if(flips % 2 != 0) cur = -cur;
      if(cur > 0){
        b.push_back(i+1);
        flips++;
      }
    }
    cout << b.size() << endl;
    for(int i=0; i<b.size(); i++) cout << b[i] << (i==b.size()-1 ? "" : " ");
    cout << endl;
  }
  return 0;
}
