#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    vector<int> d(3,0);
    int n;
    cin>>n;
    for(int i=0; i<n; i++){int a; cin>>a; d[a]++;}
    int a=d[2];
    if(d[1]%2==0) a=min(a, d[1]/2);
    cout<<a<<endl;
  }
}
