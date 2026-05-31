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
    unordered_map<int, int> mp;
    vector<int> d(n);
    int m=INT_MIN;
    for(int &x:d) {cin>>x, mp[x]++; m=max(m,mp[x]);}
    cout<<n-m<<endl;
  }
}
