#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int n;
  cin>>n;
  vector<int> d(n);
  for(int& x:d) cin>>x;
  int c=0;
  for(int i=0; i<n-1; i++) if(d[i]%2==1 && d[i+1]%2==0)  c++;
  cout<<c<<endl;
}
