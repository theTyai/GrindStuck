#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {
  if(b == 0) {
    return a;
  }
  return gcd(b, a % b);
}
int main() {
  int t;
  cin >> t;
  while(t--) {
    int n;
    cin >> n;
    string s;
    cin >> s;
    int bestZero = 0;
    int bestOne = INT_MAX;
    int i = 0;
    while(i < n) {
      if(s[i] == '0') {
        int j = i;
        while(j < n && s[j] == '0') {
          j++;
        }
        if(j < n) {
          int k = j;
          while(k < n && s[k] == '1') {
            k++;
          }
          int zero = j - i;
          int one = k - j;
          if(zero > bestZero || (zero == bestZero && one < bestOne)) {
            bestZero = zero;
            bestOne = one;
          }
        }
        i = j;
      }
      else {
        i++;
      }
    }
    if(bestZero == 0) {
      cout << s << endl;
    }
    else {
      cout << string(bestZero, '0') << string(bestOne, '1') << endl;
    }
  }
  return 0;
}
