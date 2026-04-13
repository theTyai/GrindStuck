#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll gcd(ll a, ll b) {if(b==0) {return a;} return gcd(b, a%b);}

int main(){
  int t; 
  cin>>t;
  while(t--)
  {
    int n; 
    cin>>n;
    string d; 
    cin>>d;
    int m0=0,c0=0;
    for(char x:d)
    {
      if(x=='0') c0++; 
      else {m0=max(m0,c0); c0=0;}
    }
    m0=max(m0,c0);
    
    int s0=0,e0=0;
    for(char x:d)
    {
      if(x=='0') s0++; 
      else break;
    }
    for(int i=n-1; i>=0; i--)
    {
      if(d[i]=='0') e0++; 
      else break;
    }
    m0=max(m0,s0+e0);
    
    cout<<m0<<endl;
  }
}
