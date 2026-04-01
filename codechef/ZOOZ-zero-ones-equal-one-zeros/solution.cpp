#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    string ans="";
    int n;
    cin>>n;
    for(int i=0; i<n; i++)
    {
      if(i==0||i==n-1) ans+='1';
      else ans+='0';
    }
    cout<<ans<<endl;
  }
}
