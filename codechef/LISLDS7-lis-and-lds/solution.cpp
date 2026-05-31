#include <bits/stdc++.h>

using namespace std;
#define ll long long
void fast_io() {
  ios::sync_with_stdio(0);
  cin.tie(0);
}
#define f(n) for (int i = 0; i < n; i++)

int main() {
  fast_io();
  int t;
  cin >> t;
  while (t--) {
    ll n, i;
    cin >> n;
    vector < ll > a(n, 0);
    f(n) cin >> a[i];
    ll x = 0;
    f(n) {
      if (a[i] > 1) x += 2;
      else if (a[i] == 1) x += 1;
    }
    cout << (x + 1) / 2 << endl;
  }
  return 0;
}
