#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int n;
  cin>>n;
  int t=n,s=0;
  while(t--)
  {
    int a;
    cin>>a;
    s+=a;
  }
  cout<<(double)s/n<<endl;
}
