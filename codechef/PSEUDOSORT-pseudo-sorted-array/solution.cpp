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
    int c=0;
    for(int i=0; i<n-1; i++) if(d[i]>d[i+1]) {swap(d[i], d[i+1]); break;}
    for(int i=0; i<n-1; i++) if(d[i]>d[i+1]) {c++; break;}
    cout<<(c==0?"YES":"NO")<<endl;
  }
}
