#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int x;
  cin>>x;
  cout<<1000*pow(2,4-x)<<endl;
}
