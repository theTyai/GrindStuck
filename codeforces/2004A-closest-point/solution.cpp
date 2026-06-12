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
    if(n==2 && (abs(d[0]-d[1])>1)) cout<<"YES"<<endl;
    else cout<<"NO"<<endl;
  }
}
