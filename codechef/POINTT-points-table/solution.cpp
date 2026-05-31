#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int x, y, a, b;
  cin >> x >> y >> a >> b;
  
  if (x > a) {
      cout << "Alice" << endl;
  } else if (a > x) {
      cout << "Bob" << endl;
  } else {
      // Primary scores are equal, check secondary scores
      if (y >= b) {
          cout << "Alice" << endl;
      } else {
          cout << "Bob" << endl;
      }
  }
  
  return 0;
}
