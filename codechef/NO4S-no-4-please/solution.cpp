#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n;
    cin>>n;
    vector<int> d(n);
    unordered_map<int, int> mp;
    for(int &x:d) {
      cin>>x;
      mp[x]++;
    }
    int c=0;
    c+=min(mp[1], mp[3]);
    if(mp[2] > 1) c+=(mp[2] - 1);

        cout << c <<endl;
  }
}
