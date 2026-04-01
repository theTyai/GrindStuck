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
    vector<int>d(n);
    for(auto &x:d) cin>>x;
    sort(d.begin(),d.end());
    int c=0;
    for(int x:d) if(x!=d[0] && x!=d[d.size()-1]) c++;
    cout<<c<<endl;
  }
}
