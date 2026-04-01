#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    double a,b;
    cin>>a>>b;
    if((a/100)<(b/225)) cout<<"Small"<<endl;
    else if((a/100)==(b/225)) cout<<"Equal"<<endl;
    else cout<<"Large"<<endl;
  }
}
