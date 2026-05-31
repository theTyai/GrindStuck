#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() 
{
  int n;
  cin>>n;
  cout<<(n>=5?n*85:n*100)<<endl;
}
