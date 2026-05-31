#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int s[3];
    cin>>s[0]>>s[1]>>s[2];
    sort(s, s+3);
    cout<<((s[0]+s[1]>s[2])?0:((s[2]+1)-(s[0]+s[1])))<<endl;
  }
}
