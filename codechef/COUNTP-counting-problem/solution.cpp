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
    for(int &x:d) {cin>>x; if(x%2==0) mp[2]++; else mp[1]++;}
    if(mp[1] && mp[1]%2==0) cout<<"YES"<<endl;
    else cout<<"NO"<<endl;
  }
}
