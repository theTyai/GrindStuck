#include <bits/stdc++.h>

using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector < long long > a(n);
    for (auto & x: a) cin >> x;

    unordered_map < long long, int > f;
    for (auto x: a) f[x]++;

    vector < long long > v;
    for (auto & p: f) v.push_back(p.first);

    sort(v.begin(), v.end(), [](long long x, long long y) {
      int bx = __builtin_popcountll(x), by = __builtin_popcountll(y);
      return bx != by ? bx < by : x < y;
    });

    int m = v.size(), ans = 0;
    vector < int > dp(m);
    for (int i = 0; i < m; i++) {
      dp[i] = f[v[i]];
      for (int j = 0; j < i; j++)
        if ((v[j] & v[i]) == v[j]) dp[i] = max(dp[i], dp[j] + f[v[i]]);
      ans = max(ans, dp[i]);
    }

    cout << ans << "\n";
  }
}
