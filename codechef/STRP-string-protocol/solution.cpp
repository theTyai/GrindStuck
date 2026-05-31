#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main() {
  int t;
  cin>>t;
  while(t--)
  {
    int n;
    cin>>n;
    string s;
    cin>>s;
    int i=0,a=0;
    while(i<n)
    {
      if(s[i]==s[i+1]) {a++; i+=2;}
      else {i++;a++;}
    }
    cout<<a<<endl;
  }
}
