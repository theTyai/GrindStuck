#include <bits/stdc++.h>

using namespace std;
#define ll long long
ll gcd(ll a, ll b) {
  if (b == 0) return a;
  return gcd(b, a % b);
}
#define MOD 998244353

ll modpow(ll base, ll exp) {
  ll result = 1;
  base %= MOD;
  while (exp > 0) {
    if (exp % 2 == 1) result = (result * base) % MOD;
    base = (base * base) % MOD;
    exp /= 2;
  }
  return result;
}

vector < ll > fact, inv_fact;

void precompute(int max_n) {
  fact.resize(max_n + 1);
  inv_fact.resize(max_n + 1);
  fact[0] = 1;
  for (int i = 1; i <= max_n; ++i) fact[i] = fact[i - 1] * i % MOD;
  inv_fact[max_n] = modpow(fact[max_n], MOD - 2);
  for (int i = max_n - 1; i >= 0; --i) inv_fact[i] = inv_fact[i + 1] * (i + 1) % MOD;
}

vector < ll > perm;

void precompute_permutations(int K) {
  perm.resize(K + 1);
  perm[0] = 1;
  for (int i = 1; i <= K; ++i) perm[i] = perm[i - 1] * (K - (i - 1)) % MOD;
}

// Function to calculate cnt_ge(x) based on permutations and modular exponentiation
ll cnt_ge(int x, int N, int K) {
  if (x > K) return 0;
  ll P = perm[x];
  ll base = (K - (x - 1)) % MOD;
  base = (base + MOD) % MOD;
  ll powpart = modpow(base, N - x);
  return (P * powpart) % MOD;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int T;
  cin >> T;

  int max_K = 1000;
  precompute(max_K);

  while (T--) {
    int N, K;
    cin >> N >> K;

    precompute_permutations(K);

    vector < ll > ans(N + 2, 0);
    ll total = 0;

    for (int x = 1; x <= N - 1; ++x) {
      ll ge_x = cnt_ge(x, N, K);
      ll ge_x1 = cnt_ge(x + 1, N, K);
      ans[x] = (ge_x - ge_x1 + MOD) % MOD;
      total = (total + x * ans[x]) % MOD;
    }

    cout << (total + MOD) % MOD << '\n';
  }

  return 0;
}
