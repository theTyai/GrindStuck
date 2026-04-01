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
    vector<int> d(n+1);
    for(auto &x:d) cin>>x;
    int m=INT_MAX;
    for(int i=1; i<d.size(); i++) m= min(m, max(d[i], d[i-1]));
    cout<<m<<endl;
  }
}
