#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--) {
    int n;
    cin >> n;
    if(n < 3) {
      cout << -1 << endl;
    } else {
      vector<vector<int>> a(n, vector<int>(n, 0));

      for(int j = 0; j < n; j++) a[0][j] = 1;

      for(int i = 0; i < n; i++) a[i][n-1] = 1;
      a[1][n-2] = 1; 
      a[2][n-2] = 1;

      for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
          cout << a[i][j] << " ";
        }
        cout << endl;
      }
    }
  }
}
