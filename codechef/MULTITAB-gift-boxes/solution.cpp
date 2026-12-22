#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}
void fast_io() {ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);}

int main() {
  fast_io();
  int t;
  cin>>t;
  while(t--)
  {
    int a,b;
    cin>>a>>b;
    cout<<((3*a<=b)?"YES":"NO")<<endl;
  }
}
