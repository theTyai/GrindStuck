#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t,x=0;
  cin>>t;
  while(t--)
  {
    string s;
    cin>>s;
    if(s[0]=='X')
    {
      if(s[1]=='+') x++;
      else x--;
    }else{
      if(s[0]=='+') x++;
      else x--;
    }
  }
  cout<<x<<endl;
}
