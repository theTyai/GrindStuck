#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n,k;
    cin>>n>>k;
    vector<int> d(n);
    for(int &x:d) cin>>x;
        int sum = 0;

        // First window
        for (int i = 0; i < k; i++) {
            sum += d[i];
        }

        int mx = sum;

        // Slide the window
        for (int i = k; i < n; i++) {
            sum += d[i];
            sum -= d[i - k];

            mx = max(mx, sum);
        }

        cout << mx << endl;
  }
}
