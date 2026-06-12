#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin >> t;
  while(t--)
  {
    string s;
    cin >> s;
    int len = s.length();
    vector<int> d;
    for(int i = 0; i < len; i++) {
      if(s[i] != '0') {
        int power = 1;
        for(int j = 0; j < len - 1 - i; j++) power *= 10;
        d.push_back((s[i] - '0') * power);
      }
    }
        
    cout << d.size() << endl;
    for(int i = 0; i < d.size(); i++) cout << d[i] << (i == d.size() - 1 ? "" : " ");
    cout << endl;
    }
    return 0;
}
