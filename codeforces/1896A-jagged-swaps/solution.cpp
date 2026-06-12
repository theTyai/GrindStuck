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
    for(int &x:d) cin>>x;
    if(d[0]!=1 || d[0]>d[1]) cout<<"No"<<endl;
    else cout<<"Yes"<<endl;
  }
}
