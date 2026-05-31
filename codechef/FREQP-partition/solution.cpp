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
    int m=INT_MIN;
    for(int i=0; i<n; i++)
    {
      int x;
      cin>>x;
      mp[x]++;
      m=max(m,mp[x]);
    }
    cout<<n-m+1<<endl;
  }
}
