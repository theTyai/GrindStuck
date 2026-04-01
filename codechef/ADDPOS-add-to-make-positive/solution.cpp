#include <bits/stdc++.h>

using namespace std;
#define ll long long
ll gcd(ll a, ll b) {
  if (b == 0) {
    return a;
  }
  return gcd(b, a % b);
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;

    vector < int > d(n);
    ll s = 0;

    for (auto & x: d) {
      cin >> x;
      s += x;
    }

    if (s > 0) {
      cout << 0 << endl;
    } else {
      cout << (-s + n - 1) / n << endl;
    }
  }
}
