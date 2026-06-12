#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    string a, b;
    cin >> a >> b;

    int bal1 = 0, bal2 = 0;
    bool possible = true;

    for (int i = 0; i < n; ++i) {
      if (a[i] == b[i]) {
        bal1 += (a[i] == '(' ? 1 : -1);
        bal2 += (a[i] == '(' ? 1 : -1);
      } else {
        // We have one '(' and one ')'
        // We want to give '(' to the one with the lower balance
        if (bal1 < bal2) {
          bal1 += 1;
          bal2 -= 1;
        } else {
          bal2 += 1;
          bal1 -= 1;
        }
      }
      if (bal1 < 0 || bal2 < 0) {
        possible = false;
      }
    }

    if (possible && bal1 == 0 && bal2 == 0) {
      cout << "YES" << endl;
    } else {
      cout << "NO" << endl;
    }
  }
}
