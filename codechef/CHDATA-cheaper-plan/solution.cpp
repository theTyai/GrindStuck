#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int f, c,g;
  cin>>f>>c>>g;
  int a=f, b=c*g;
  if(a>b) cout<<"B";
  else if(a<b) cout<<"A";
  else cout<<"EQUAL";
}
