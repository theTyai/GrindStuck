#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int n,m;
  cin>>n>>m;
  int l=n-m;
  cout<<(l>0?l:0)<<endl;
}
