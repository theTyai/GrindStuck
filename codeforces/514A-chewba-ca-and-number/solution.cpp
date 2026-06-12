#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  string s;
  cin >> s;

  for (int i = 0; i < s.length(); i++) {
    int digit = s[i] - '0';
    if (digit > 4) {
      if (i == 0 && digit == 9) continue;
      s[i] = (9 - digit) + '0';
    }
  }
  cout<<s<<endl;
}
