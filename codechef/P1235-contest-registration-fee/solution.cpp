#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a,ll b){if(b==0){return a;}return gcd(b,a%b);}

int main(){
  int x,y;
  cin>>x>>y;
  if(y>x) cout<<100;
  else cout<<0;
}
